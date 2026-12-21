/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#include <iostream>
#include "Member.h"

using namespace std;

Member::Member() : User() {
    activeLoans = 0;
    totalBorrowed = 0;
}

Member::Member(int id, const string& userName, const string& dept)
    : User(id, userName, dept) {
    activeLoans = 0;
    totalBorrowed = 0;
}

int Member::getActiveLoans() const {
    return activeLoans;
}

int Member::getTotalBorrowed() const {
    return totalBorrowed;
}

void Member::setActiveLoans(int loans) {
    if (loans >= 0) {
        activeLoans = loans;
    }
}

void Member::setTotalBorrowed(int borrowed) {
    if (borrowed >= 0) {
        totalBorrowed = borrowed;
    }
}

void Member::addLoan() {
    activeLoans++;
    totalBorrowed++;
}

void Member::completeLoan() {
    if (activeLoans > 0) {
        activeLoans--;
    }
}

int Member::getBorrowingLimit() const {
    return 3;
}

int Member::getMaxLoanDays() const {
    return 14;
}

void Member::displayInfo() const {
    cout << "Role: " << getRole()
         << " | ID: " << userId
         << " | Name: " << name
         << " | Department: " << department
         << " | Active Loans: " << activeLoans << "/" << getBorrowingLimit()
         << " | Total Borrowed: " << totalBorrowed
         << " | Max Loan Days: " << getMaxLoanDays()
         << endl;
}

string Member::getRole() const {
    return "Student";
}
