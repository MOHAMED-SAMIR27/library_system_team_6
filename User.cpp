/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#include "User.h"

using namespace std;

int User::totalUsers = 0;

User::User() {
    userId = 0;
    name = "";
    department = "";
    totalUsers++;
}

User::User(int id, const string& userName, const string& dept) {
    userId = id;
    name = userName;
    department = dept;
    totalUsers++;
}

User::~User() {
}

int User::getUserId() const {
    return userId;
}

string User::getName() const {
    return name;
}

string User::getDepartment() const {
    return department;
}

void User::setUserId(int id) {
    userId = id;
}

void User::setName(const string& userName) {
    name = userName;
}

void User::setDepartment(const string& dept) {
    department = dept;
}

int User::getTotalUsers() {
    return totalUsers;
}
