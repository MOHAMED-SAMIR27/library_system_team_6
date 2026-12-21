/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#include <string>
#include "LoanPeriod.h"

using namespace std;

LoanPeriod::LoanPeriod() {
    startDay = 1;
    durationDays = 1;
}

LoanPeriod::LoanPeriod(int start, int duration) {
    if (start <= 0) {
        start = 1;
    }
    if (duration <= 0) {
        duration = 1;
    }
    startDay = start;
    durationDays = duration;
}

int LoanPeriod::getStartDay() const {
    return startDay;
}

int LoanPeriod::getDurationDays() const {
    return durationDays;
}

int LoanPeriod::getDueDay() const {
    return startDay + durationDays;
}

void LoanPeriod::setStartDay(int start) {
    if (start > 0) {
        startDay = start;
    }
}

void LoanPeriod::setDurationDays(int duration) {
    if (duration > 0) {
        durationDays = duration;
    }
}

bool LoanPeriod::operator==(const LoanPeriod& other) const {
    return (startDay == other.startDay && durationDays == other.durationDays);
}

string LoanPeriod::toString() const {
    return "day " + to_string(startDay) + " to day " + to_string(getDueDay());
}