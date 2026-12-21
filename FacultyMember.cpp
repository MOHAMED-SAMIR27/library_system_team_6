/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#include <iostream>
#include "FacultyMember.h"

using namespace std;

FacultyMember::FacultyMember()
    : Member(), academicRank(""), officeRoom("") {
}

FacultyMember::FacultyMember(int id, const string& userName, const string& dept,
                             const string& rank, const string& room)
    : Member(id, userName, dept), academicRank(rank), officeRoom(room) {
}

FacultyMember::FacultyMember(const Member& m, const string& rank, const string& room)
    : Member(m.getUserId(), m.getName(), m.getDepartment()),
      academicRank(rank), officeRoom(room) {
    setActiveLoans(m.getActiveLoans());
    setTotalBorrowed(m.getTotalBorrowed());
}

string FacultyMember::getAcademicRank() const {
    return academicRank;
}

string FacultyMember::getOfficeRoom() const {
    return officeRoom;
}

void FacultyMember::setAcademicRank(const string& rank) {
    academicRank = rank;
}

void FacultyMember::setOfficeRoom(const string& room) {
    officeRoom = room;
}

int FacultyMember::getBorrowingLimit() const {
    return 5;
}

int FacultyMember::getMaxLoanDays() const {
    return 28;
}

void FacultyMember::displayInfo() const {
    cout << "Role: " << getRole()
         << " | ID: " << userId
         << " | Name: " << name
         << " | Department: " << department
         << " | Rank: " << academicRank
         << " | Office: " << officeRoom
         << " | Active Loans: " << getActiveLoans() << "/" << getBorrowingLimit()
         << " | Total Borrowed: " << getTotalBorrowed()
         << " | Max Loan Days: " << getMaxLoanDays()
         << endl;
}

string FacultyMember::getRole() const {
    return "Faculty";
}