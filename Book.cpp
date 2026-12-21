/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#include "Book.h"
#include <iostream>
using namespace std;

Book::Book() {
    bookId = 0;
    title = "";
    author = "";
    category = BookCategory::SCIENCE;
    format = BookFormat::PRINTED;
    totalCopies = 0;
    availableCopies = 0;
}

Book::Book(int id, string t, string a, BookCategory cat, BookFormat fmt, int total) {
    bookId = id;
    title = t;
    author = a;
    category = cat;
    format = fmt;
    if (total < 0) {
        total = 0;
    }
    totalCopies = total;
    availableCopies = total;
}

int Book::getBookId() const {
    return bookId;
}

string Book::getTitle() const {
    return title;
}

string Book::getAuthor() const {
    return author;
}

BookCategory Book::getCategory() const {
    return category;
}

BookFormat Book::getFormat() const {
    return format;
}

int Book::getTotalCopies() const {
    return totalCopies;
}

int Book::getAvailableCopies() const {
    return availableCopies;
}

void Book::setBookId(int id) {
    bookId = id;
}

void Book::setTitle(string t) {
    title = t;
}

void Book::setAuthor(string a) {
    author = a;
}

void Book::setCategory(BookCategory cat) {
    category = cat;
}

void Book::setFormat(BookFormat fmt) {
    format = fmt;
}

void Book::setTotalCopies(int total) {
    if (total >= 0) {
        totalCopies = total;
        if (availableCopies > totalCopies) {
            availableCopies = totalCopies;
        }
    }
}

void Book::setAvailableCopies(int available) {
    if (available >= 0 && available <= totalCopies) {
        availableCopies = available;
    }
}

bool Book::isAvailable() const {
    return availableCopies > 0;
}

bool Book::borrowCopy() {
    if (availableCopies > 0) {
        availableCopies--;
        return true;
    }
    return false;
}

void Book::returnCopy() {
    if (availableCopies < totalCopies) {
        availableCopies++;
    }
}

void Book::displayBook() const {
    cout << "Book ID: " << bookId
         << " | Title: " << title
         << " | Author: " << author
         << " | Category: " << bookCategoryToString(category)
         << " | Format: " << bookFormatToString(format)
         << " | Copies: " << availableCopies << "/" << totalCopies
         << endl;
}