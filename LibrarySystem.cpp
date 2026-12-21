/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#include <iostream>
#include <string>
#include <iomanip>
#include "LibrarySystem.h"
#include "User.h"

using namespace std;

// Helper to read an int safely without crashing on letters
static bool readInt(int& value) {
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    cin.ignore(10000, '\n');
    return true;
}

// Helper for polymorphism display using base pointer
static void showUser(const User* u) {
    if (u != nullptr) {
        u->displayInfo();
    }
}

LibrarySystem::LibrarySystem() {
    memberCap = 100;
    bookCap = 50;
    listCap = 100;
    borrowingCap = 300;

    memberCount = 0;
    bookCount = 0;
    listCount = 0;
    borrowingCount = 0;

    nextMemberId = 1;
    nextBookId = 1;
    nextListId = 1;
    nextBorrowingId = 1;

    members = new Member*[memberCap];
    books = new Book*[bookCap];
    readingLists = new ReadingList*[listCap];
    borrowings = new Borrowing*[borrowingCap];

    for (int i = 0; i < memberCap; i++) members[i] = nullptr;
    for (int i = 0; i < bookCap; i++) books[i] = nullptr;
    for (int i = 0; i < listCap; i++) readingLists[i] = nullptr;
    for (int i = 0; i < borrowingCap; i++) borrowings[i] = nullptr;

    // Add sample books (at least 6, with a REFERENCE book)
    books[bookCount++] = new Book(nextBookId++, "Starting Out with C++", "Tony Gaddis", BookCategory::TECHNOLOGY, BookFormat::PRINTED, 3);
    books[bookCount++] = new Book(nextBookId++, "Clean Code", "Robert Martin", BookCategory::TECHNOLOGY, BookFormat::PRINTED, 2);
    books[bookCount++] = new Book(nextBookId++, "General Physics", "Hugh Young", BookCategory::SCIENCE, BookFormat::PRINTED, 4);
    books[bookCount++] = new Book(nextBookId++, "The Days", "Taha Hussein", BookCategory::LITERATURE, BookFormat::PRINTED, 2);
    books[bookCount++] = new Book(nextBookId++, "History of Egypt", "Salima Ikram", BookCategory::HISTORY, BookFormat::PRINTED, 2);
    books[bookCount++] = new Book(nextBookId++, "Oxford English Dictionary", "Oxford Press", BookCategory::LITERATURE, BookFormat::REFERENCE, 1);
}

LibrarySystem::~LibrarySystem() {
    for (int i = 0; i < borrowingCount; i++) {
        delete borrowings[i];
    }
    delete[] borrowings;

    for (int i = 0; i < listCount; i++) {
        delete readingLists[i];
    }
    delete[] readingLists;

    for (int i = 0; i < bookCount; i++) {
        delete books[i];
    }
    delete[] books;

    for (int i = 0; i < memberCount; i++) {
        delete members[i];
    }
    delete[] members;
}

Member* LibrarySystem::findMember(int id) const {
    for (int i = 0; i < memberCount; i++) {
        if (members[i] != nullptr && members[i]->getUserId() == id) {
            return members[i];
        }
    }
    return nullptr;
}

Book* LibrarySystem::findBook(int id) const {
    for (int i = 0; i < bookCount; i++) {
        if (books[i] != nullptr && books[i]->getBookId() == id) {
            return books[i];
        }
    }
    return nullptr;
}

Borrowing* LibrarySystem::findBorrowing(int id) const {
    for (int i = 0; i < borrowingCount; i++) {
        if (borrowings[i] != nullptr && borrowings[i]->getBorrowingId() == id) {
            return borrowings[i];
        }
    }
    return nullptr;
}

ReadingList* LibrarySystem::findReadingList(int id) const {
    for (int i = 0; i < listCount; i++) {
        if (readingLists[i] != nullptr && readingLists[i]->getListId() == id) {
            return readingLists[i];
        }
    }
    return nullptr;
}

bool LibrarySystem::hasActiveLoan(const Member* member, const Book* book) const {
    if (member == nullptr || book == nullptr) {
        return false;
    }
    for (int i = 0; i < borrowingCount; i++) {
        if (borrowings[i]->getStatus() == BorrowingStatus::ACTIVE &&
            borrowings[i]->getMember() == member &&
            borrowings[i]->getBook() == book) {
            return true;
        }
    }
    return false;
}

void LibrarySystem::registerMember() {
    if (memberCount >= memberCap) {
        cout << "Cannot add more members. System is full." << endl;
        return;
    }

    int typeChoice;
    cout << "Member type (1 = Student, 2 = Faculty): ";
    if (!readInt(typeChoice) || (typeChoice != 1 && typeChoice != 2)) {
        cout << "Invalid choice. Enter 1 or 2." << endl;
        return;
    }

    MemberType type;
    if (typeChoice == 1) {
        type = MemberType::STUDENT;
    } else {
        type = MemberType::FACULTY;
    }

    string name;
    cout << "Enter name: ";
    getline(cin, name);
    if (name.empty()) {
        cout << "Name cannot be empty." << endl;
        return;
    }

    string dept;
    cout << "Enter department: ";
    getline(cin, dept);
    if (dept.empty()) {
        cout << "Department cannot be empty." << endl;
        return;
    }

    if (type == MemberType::STUDENT) {
        int id = nextMemberId++;
        members[memberCount] = new Member(id, name, dept);
        memberCount++;
        cout << "Student registered! Member ID: " << id << endl;
    } else {
        string rank;
        cout << "Enter academic rank: ";
        getline(cin, rank);
        if (rank.empty()) {
            cout << "Rank cannot be empty." << endl;
            return;
        }

        string room;
        cout << "Enter office room: ";
        getline(cin, room);
        if (room.empty()) {
            cout << "Office room cannot be empty." << endl;
            return;
        }

        int id = nextMemberId++;
        members[memberCount] = new FacultyMember(id, name, dept, rank, room);
        memberCount++;
        cout << "Faculty member registered! Member ID: " << id << endl;
    }
}

void LibrarySystem::createReadingList() {
    if (listCount >= listCap) {
        cout << "Cannot create more reading lists. System is full." << endl;
        return;
    }

    int memberId;
    cout << "Enter Member ID: ";
    if (!readInt(memberId)) {
        cout << "Invalid Member ID." << endl;
        return;
    }

    Member* m = findMember(memberId);
    if (m == nullptr) {
        cout << "Member not found." << endl;
        return;
    }

    // R9: each member can only have one reading list
    for (int i = 0; i < listCount; i++) {
        if (readingLists[i]->getOwner() == m) {
            cout << "This member already has a reading list (ID: "
                 << readingLists[i]->getListId() << ")." << endl;
            return;
        }
    }

    string listName;
    cout << "Enter list name: ";
    getline(cin, listName);
    if (listName.empty()) {
        cout << "List name cannot be empty." << endl;
        return;
    }

    int id = nextListId++;
    readingLists[listCount] = new ReadingList(id, listName, m);
    listCount++;
    cout << "Reading list created! List ID: " << id << endl;
}

void LibrarySystem::addBookToList() {
    int listId;
    cout << "Enter Reading List ID: ";
    if (!readInt(listId)) {
        cout << "Invalid List ID." << endl;
        return;
    }

    ReadingList* list = findReadingList(listId);
    if (list == nullptr) {
        cout << "Reading list not found." << endl;
        return;
    }

    int bookId;
    cout << "Enter Book ID: ";
    if (!readInt(bookId)) {
        cout << "Invalid Book ID." << endl;
        return;
    }

    Book* b = findBook(bookId);
    if (b == nullptr) {
        cout << "Book not found." << endl;
        return;
    }

    // Check first so we print a clear message before calling +=
    if (list->contains(b)) {
        cout << "This book is already in the reading list." << endl;
        return;
    }

    *list += b;
    cout << "Book added to reading list." << endl;
}

void LibrarySystem::removeBookFromList() {
    int listId;
    cout << "Enter Reading List ID: ";
    if (!readInt(listId)) {
        cout << "Invalid List ID." << endl;
        return;
    }

    ReadingList* list = findReadingList(listId);
    if (list == nullptr) {
        cout << "Reading list not found." << endl;
        return;
    }

    int bookId;
    cout << "Enter Book ID: ";
    if (!readInt(bookId)) {
        cout << "Invalid Book ID." << endl;
        return;
    }

    Book* b = findBook(bookId);
    if (b == nullptr) {
        cout << "Book not found." << endl;
        return;
    }

    if (!list->contains(b)) {
        cout << "This book is not in the reading list." << endl;
        return;
    }

    *list -= b;
    cout << "Book removed from reading list." << endl;
}

void LibrarySystem::borrowBook() {
    if (borrowingCount >= borrowingCap) {
        cout << "Cannot add more borrowings. System is full." << endl;
        return;
    }

    int memberId;
    cout << "Enter Member ID: ";
    if (!readInt(memberId)) {
        cout << "Invalid Member ID." << endl;
        return;
    }

    Member* m = findMember(memberId);
    if (m == nullptr) {
        cout << "Member not found." << endl;
        return;
    }

    int bookId;
    cout << "Enter Book ID: ";
    if (!readInt(bookId)) {
        cout << "Invalid Book ID." << endl;
        return;
    }

    Book* b = findBook(bookId);
    if (b == nullptr) {
        cout << "Book not found." << endl;
        return;
    }

    int startDay;
    cout << "Enter start day: ";
    if (!readInt(startDay)) {
        cout << "Invalid day." << endl;
        return;
    }

    int duration;
    cout << "Enter duration in days (1 to " << m->getMaxLoanDays() << "): ";
    if (!readInt(duration)) {
        cout << "Invalid duration." << endl;
        return;
    }

    // Check rules R1 to R6 before updating anything (R10)
    if (startDay <= 0) {
        cout << "Start day must be positive." << endl;
        return;
    }

    if (duration < 1 || duration > m->getMaxLoanDays()) {
        cout << "Duration must be between 1 and " << m->getMaxLoanDays() << " days." << endl;
        return;
    }

    if (m->getActiveLoans() >= m->getBorrowingLimit()) {
        cout << "Borrowing limit reached (" << m->getBorrowingLimit() << " books max)." << endl;
        return;
    }

    if (b->getFormat() == BookFormat::REFERENCE) {
        cout << "Reference books cannot be borrowed." << endl;
        return;
    }

    if (!b->isAvailable()) {
        cout << "No available copies for this book." << endl;
        return;
    }

    if (hasActiveLoan(m, b)) {
        cout << "This member already has an active loan for this book." << endl;
        return;
    }

    LoanPeriod period(startDay, duration);
    if (b->borrowCopy()) {
        m->addLoan();
        int id = nextBorrowingId++;
        borrowings[borrowingCount] = new Borrowing(id, m, b, period);
        borrowingCount++;

        cout << "Book borrowed! Borrowing ID: " << id
             << " | Due day: " << period.getDueDay() << endl;
    }
}

void LibrarySystem::returnBook() {
    int borrowingId;
    cout << "Enter Borrowing ID: ";
    if (!readInt(borrowingId)) {
        cout << "Invalid Borrowing ID." << endl;
        return;
    }

    Borrowing* br = findBorrowing(borrowingId);
    if (br == nullptr) {
        cout << "Borrowing record not found." << endl;
        return;
    }

    int returnDay;
    cout << "Enter return day: ";
    if (!readInt(returnDay)) {
        cout << "Invalid return day." << endl;
        return;
    }

    // R7: only ACTIVE borrowings can be returned
    if (br->getStatus() != BorrowingStatus::ACTIVE) {
        cout << "This borrowing is already returned." << endl;
        return;
    }

    // R6: return day must be positive and not before start day
    if (returnDay <= 0 || returnDay < br->getPeriod().getStartDay()) {
        cout << "Return day must be positive and not before day "
             << br->getPeriod().getStartDay() << "." << endl;
        return;
    }

    if (br->returnBook(returnDay)) {
        br->getMember()->completeLoan();
        cout << "Book returned successfully!" << endl;
        cout << "Late fee: " << fixed << setprecision(2)
             << br->getLateFee() << " EGP" << endl;
    } else {
        cout << "Could not return the book." << endl;
    }
}

void LibrarySystem::viewBooks() const {
    if (bookCount == 0) {
        cout << "No books in the library." << endl;
        return;
    }
    for (int i = 0; i < bookCount; i++) {
        books[i]->displayBook();
    }
}

void LibrarySystem::viewReadingLists() const {
    if (listCount == 0) {
        cout << "No reading lists yet." << endl;
        return;
    }
    for (int i = 0; i < listCount; i++) {
        cout << *readingLists[i] << endl << endl;
    }
}

void LibrarySystem::viewBorrowings() const {
    if (borrowingCount == 0) {
        cout << "No borrowings yet." << endl;
        return;
    }
    for (int i = 0; i < borrowingCount; i++) {
        cout << *borrowings[i] << endl << endl;
    }
}

void LibrarySystem::displayAllMembers() const {
    if (memberCount == 0) {
        cout << "No members registered yet." << endl;
        return;
    }
    for (int i = 0; i < memberCount; i++) {
        showUser(members[i]);
    }
}

void LibrarySystem::menu() {
    int choice = 0;
    do {
        cout << "\n--- CampusLibrary Egypt ---" << endl;
        cout << "1. Register Member" << endl;
        cout << "2. Create Reading List" << endl;
        cout << "3. Add Book to Reading List" << endl;
        cout << "4. Remove Book from Reading List" << endl;
        cout << "5. Borrow a Book" << endl;
        cout << "6. Return a Book" << endl;
        cout << "7. View Library Books" << endl;
        cout << "8. View Reading Lists" << endl;
        cout << "9. View All Borrowings" << endl;
        cout << "10. View All Members" << endl;
        cout << "11. Exit" << endl;
        cout << "Enter choice: ";

        if (!readInt(choice)) {
            choice = 0;
        }

        switch (choice) {
            case 1:
                registerMember();
                break;
            case 2:
                createReadingList();
                break;
            case 3:
                addBookToList();
                break;
            case 4:
                removeBookFromList();
                break;
            case 5:
                borrowBook();
                break;
            case 6:
                returnBook();
                break;
            case 7:
                viewBooks();
                break;
            case 8:
                viewReadingLists();
                break;
            case 9:
                viewBorrowings();
                break;
            case 10:
                displayAllMembers();
                break;
            case 11:
                cout << "Exiting program. Bye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please enter 1 to 11." << endl;
                break;
        }
    } while (choice != 11);
}