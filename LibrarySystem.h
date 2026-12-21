/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#ifndef LIBRARYSYSTEM_H
#define LIBRARYSYSTEM_H

#include "Member.h"
#include "FacultyMember.h"
#include "Book.h"
#include "ReadingList.h"
#include "Borrowing.h"

using namespace std;

class LibrarySystem {
private:
    Member** members;
    Book** books;
    ReadingList** readingLists;
    Borrowing** borrowings;

    int memberCap;
    int bookCap;
    int listCap;
    int borrowingCap;

    int memberCount;
    int bookCount;
    int listCount;
    int borrowingCount;

    int nextMemberId;
    int nextBookId;
    int nextListId;
    int nextBorrowingId;

public:
    LibrarySystem();
    ~LibrarySystem();

    Member* findMember(int id) const;
    Book* findBook(int id) const;
    Borrowing* findBorrowing(int id) const;
    ReadingList* findReadingList(int id) const;
    bool hasActiveLoan(const Member* member, const Book* book) const;

    void registerMember();
    void createReadingList();
    void addBookToList();
    void removeBookFromList();
    void borrowBook();
    void returnBook();
    void viewBooks() const;
    void viewReadingLists() const;
    void viewBorrowings() const;
    void displayAllMembers() const;
    void menu();
};

#endif