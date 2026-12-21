/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    int userId;
    std::string name;
    std::string department;
    static int totalUsers;

public:
    User();
    User(int id, const std::string& userName, const std::string& dept);
    virtual ~User();

    int getUserId() const;
    std::string getName() const;
    std::string getDepartment() const;

    void setUserId(int id);
    void setName(const std::string& userName);
    void setDepartment(const std::string& dept);

    static int getTotalUsers();

    virtual void displayInfo() const = 0;
    virtual std::string getRole() const = 0;
};

#endif