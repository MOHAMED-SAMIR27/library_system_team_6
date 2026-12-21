/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include "User.h"

using namespace std;

// Derived class representing a student library member
class Member : public User {
private:
    int activeLoans;
    int totalBorrowed;

public:
    Member();
    Member(int id, const string& userName, const string& dept);

    int getActiveLoans() const;
    int getTotalBorrowed() const;

    void setActiveLoans(int loans);
    void setTotalBorrowed(int borrowed);

    // Increases active loans and total borrowed count by one
    void addLoan();

    // Decreases active loans by one only when positive
    void completeLoan();

    virtual int getBorrowingLimit() const;
    virtual int getMaxLoanDays() const;

    void displayInfo() const override;
    string getRole() const override;
};

#endif
