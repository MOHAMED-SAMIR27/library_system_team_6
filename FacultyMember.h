/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#ifndef FACULTYMEMBER_H
#define FACULTYMEMBER_H

#include <string>
#include "Member.h"

using namespace std;

class FacultyMember : public Member {
private:
    string academicRank;
    string officeRoom;

public:
    FacultyMember();
    FacultyMember(int id, const string& userName, const string& dept,
                  const string& rank, const string& room);
    FacultyMember(const Member& m, const string& rank, const string& room);

    string getAcademicRank() const;
    string getOfficeRoom() const;

    void setAcademicRank(const string& rank);
    void setOfficeRoom(const string& room);

    int getBorrowingLimit() const override;
    int getMaxLoanDays() const override;

    void displayInfo() const override;
    string getRole() const override;
};

#endif