/*
 * Team Members:
 *1.Abdallah mohamed besher 78250143
*2.Abdelrhman ezzat 78250131
*3.Mohamed samir 78250224
*4.Mohamed hassan hosny 78250217
*5.Mohamed hosny ismael 78250218
 */
#ifndef BORROWING_H
#define BORROWING_H

#include <string>
#include <iostream>
#include "Enums.h"
#include "LoanPeriod.h"

using namespace std;

class Member;
class Book;

// This class is used to manage borrowing a book and its return details.
class Borrowing {
private:
    int borrowingId;
    Member* member;
    Book* book;
    LoanPeriod period;
    BorrowingStatus status;
    int returnDay;
    double lateFee;

    static int totalBorrowings;

public:
    // create an empty borrowing with default values
    Borrowing();

    // create a borrowing with its basic information
    Borrowing(int borrowingId, Member* member, Book* book, const LoanPeriod& period);

    // calculate the late fee depending on the return day
    double calculateLateFee(int returnDay) const;

    // mark book returned and update stuff
    bool returnBook(int returnDay);

    // compare member, book, and period
    bool operator==(const Borrowing& other) const;

    // compare due days
    bool operator>(const Borrowing& other) const;

    // print borrowing details
    friend ostream& operator<<(ostream& out, const Borrowing& borrowing);

    static int getTotalBorrowings();

    int getBorrowingId() const;
    Member* getMember() const;
    Book* getBook() const;
    LoanPeriod getPeriod() const;
    BorrowingStatus getStatus() const;
    int getReturnDay() const;
    double getLateFee() const;

    void setMember(Member* member);
    void setBook(Book* book);
    void setPeriod(const LoanPeriod& period);
};

#endif