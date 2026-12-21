/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#ifndef LOANPERIOD_H
#define LOANPERIOD_H

#include <string>

using namespace std;

// Represents the start day and duration of a book loan
class LoanPeriod {
private:
    int startDay;
    int durationDays;

public:
    LoanPeriod();
    LoanPeriod(int start, int duration);

    int getStartDay() const;
    int getDurationDays() const;
    int getDueDay() const;

    void setStartDay(int start);
    void setDurationDays(int duration);

    bool operator==(const LoanPeriod& other) const;
    string toString() const;
};

#endif