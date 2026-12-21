/*
 * Team Members:
 *1.Abdallah mohamed besher 78250143
*2.Abdelrhman ezzat 78250131 
*3.Mohamed samir 78250224
*4.Mohamed hassan hosny 78250217
*5.Mohamed hosny ismael 78250218
 */

#include "ReadingList.h"
#include "Member.h"
#include "Book.h"

using namespace std;

ReadingList::ReadingList()
    : listId(0),
      listName(""),
      owner(nullptr),
      books(new Book*[2]),
      bookCount(0),
      bookCapacity(2) {

    for (int i = 0; i < bookCapacity; i++) {
        books[i] = nullptr;
    }
}

ReadingList::ReadingList(int listId, const string& listName, Member* owner)
    : listId(listId),
      listName(listName),
      owner(owner),
      books(new Book*[2]),
      bookCount(0),
      bookCapacity(2) {

    for (int i = 0; i < bookCapacity; i++) {
        books[i] = nullptr;
    }
}

ReadingList::ReadingList(const ReadingList& other)
    : listId(other.listId),
      listName(other.listName),
      owner(other.owner),
      books(new Book*[other.bookCapacity]),
      bookCount(other.bookCount),
      bookCapacity(other.bookCapacity) {

    for (int i = 0; i < bookCapacity; i++) {
        if (i < bookCount) {
            books[i] = other.books[i];
        }
        else {
            books[i] = nullptr;
        }
    }
}

ReadingList& ReadingList::operator=(const ReadingList& other) {

    if (this == &other) {
        return *this;
    }

    Book** newBooks = new Book*[other.bookCapacity];

    for (int i = 0; i < other.bookCapacity; i++) {
        if (i < other.bookCount) {
            newBooks[i] = other.books[i];
        }
        else {
            newBooks[i] = nullptr;
        }
    }

    delete[] books;

    listId = other.listId;
    listName = other.listName;
    owner = other.owner;
    bookCount = other.bookCount;
    bookCapacity = other.bookCapacity;
    books = newBooks;

    return *this;
}

ReadingList::~ReadingList() {
    delete[] books;
    books = nullptr;
}

void ReadingList::expand() {

    int newCapacity = bookCapacity * 2;
    Book** newBooks = new Book*[newCapacity];

    for (int i = 0; i < newCapacity; i++) {
        if (i < bookCount) {
            newBooks[i] = books[i];
        }
        else {
            newBooks[i] = nullptr;
        }
    }

    delete[] books;

    books = newBooks;
    bookCapacity = newCapacity;
}

bool ReadingList::addBook(Book* book) {

    if (book == nullptr || contains(book)) {
        return false;
    }

    if (bookCount == bookCapacity) {
        expand();
    }

    books[bookCount] = book;
    bookCount++;

    return true;
}

bool ReadingList::removeBook(Book* book) {

    if (book == nullptr) {
        return false;
    }

    int foundIndex = -1;

    for (int i = 0; i < bookCount; i++) {
        if (books[i] == book) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        return false;
    }

    for (int i = foundIndex; i < bookCount - 1; i++) {
        books[i] = books[i + 1];
    }

    books[bookCount - 1] = nullptr;
    bookCount--;

    return true;
}

bool ReadingList::contains(const Book* book) const {

    if (book == nullptr) {
        return false;
    }

    for (int i = 0; i < bookCount; i++) {
        if (books[i] == book) {
            return true;
        }
    }

    return false;
}

ReadingList& ReadingList::operator+=(Book* book) {
    addBook(book);
    return *this;
}

ReadingList& ReadingList::operator-=(Book* book) {
    removeBook(book);
    return *this;
}

int ReadingList::getListId() const {
    return listId;
}

string ReadingList::getListName() const {
    return listName;
}

Member* ReadingList::getOwner() const {
    return owner;
}

int ReadingList::getBookCount() const {
    return bookCount;
}

int ReadingList::getBookCapacity() const {
    return bookCapacity;
}

Book* ReadingList::getBookAt(int index) const {

    if (index < 0 || index >= bookCount) {
        return nullptr;
    }

    return books[index];
}

void ReadingList::setListId(int listId) {
    this->listId = listId;
}

void ReadingList::setListName(const string& listName) {
    this->listName = listName;
}

void ReadingList::setOwner(Member* owner) {
    this->owner = owner;
}

ostream& operator<<(ostream& out, const ReadingList& list) {

    out << "Reading List ID: " << list.listId
        << "\nList Name: " << list.listName
        << "\nOwner: ";

    if (list.owner != nullptr) {
        out << list.owner->getName();
    }
    else {
        out << "None";
    }

    out << "\nBooks (" << list.bookCount << "):";

    if (list.bookCount == 0) {
        out << " [Empty]";
    }
    else {
        for (int i = 0; i < list.bookCount; i++) {

            out << "\n" << i + 1 << ". ";

            if (list.books[i] != nullptr) {
                out << list.books[i]->getTitle();
            }
            else {
                out << "Unknown Book";
            }
        }
    }

    return out;
}
