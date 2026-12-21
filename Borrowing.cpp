/*
 * Team Members:
 *1.Abdallah mohamed besher 78250143
*2.Abdelrhman ezzat 78250131
*3.Mohamed samir 78250224
*4.Mohamed hassan hosny 78250217
*5.Mohamed hosny ismael 78250218
 */
#include "Borrowing.h"
#include "Member.h"
#include "Book.h"

using namespace std;

int Borrowing::totalBorrowings = 0;

// start an empty active borrowing and bump of the  atotal count
Borrowing::Borrowing()
    : borrowingId(0), member(nullptr), book(nullptr), period(),
      status(BorrowingStatus::ACTIVE), returnDay(0), lateFee(0.0) {
    ++totalBorrowings;
}

// take a borrowing with id and member and  book and period with and bump a total count
Borrowing::Borrowing(int borrowingId, Member* member, Book* book, const LoanPeriod& period)
    : borrowingId(borrowingId), member(member), book(book), period(period),
      status(BorrowingStatus::ACTIVE), returnDay(0), lateFee(0.0) {
    ++totalBorrowings;
}

// 2 pounds per day past the due date 0 if on time or early
double Borrowing::calculateLateFee(int returnDay) const {
    int overdueDays = returnDay - period.getDueDay();
    if (overdueDays < 0) {
        overdueDays = 0;
    }
    return overdueDays * 2.0;
}

// return the book if it's still active and the day makes sense, then update fee and copy count
bool Borrowing::returnBook(int returnDay) {
    if (status != BorrowingStatus::ACTIVE || member == nullptr || book == nullptr) {
        return false;
    }

    if (returnDay <= 0 || returnDay < period.getStartDay()) {
        return false;
    }

    this->returnDay = returnDay;
    lateFee = calculateLateFee(returnDay);
    status = BorrowingStatus::RETURNED;
    book->returnCopy();
    return true;
}

// same member and same book and same period
bool Borrowing::operator==(const Borrowing& other) const {
    return member == other.member &&
           book == other.book &&
           period == other.period;
}

// check if this one is due later  of the other
bool Borrowing::operator>(const Borrowing& other) const {
    return period.getDueDay() > other.period.getDueDay();
}

// print the borrowing info
ostream& operator<<(ostream& out, const Borrowing& borrowing) {
    out << "Borrowing ID: " << borrowing.borrowingId
        << "\nMember: " << (borrowing.member ? borrowing.member->getName() : "N/A")
        << "\nBook: " << (borrowing.book ? borrowing.book->getTitle() : "N/A")
        << "\nDue Day: " << borrowing.period.getDueDay()
        << "\nStatus: "
        << (borrowing.status == BorrowingStatus::ACTIVE ? "ACTIVE" : "RETURNED")
        << "\nLate Fee: " << borrowing.lateFee << " EGP";
    return out;
}

int Borrowing::getTotalBorrowings() {
    return totalBorrowings;
}

int Borrowing::getBorrowingId() const { return borrowingId; }
Member* Borrowing::getMember() const { return member; }
Book* Borrowing::getBook() const { return book; }
LoanPeriod Borrowing::getPeriod() const { return period; }
BorrowingStatus Borrowing::getStatus() const { return status; }
int Borrowing::getReturnDay() const { return returnDay; }
double Borrowing::getLateFee() const { return lateFee; }

void Borrowing::setMember(Member* member) { this->member = member; }
void Borrowing::setBook(Book* book) { this->book = book; }
void Borrowing::setPeriod(const LoanPeriod& period) { this->period = period; }