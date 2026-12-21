/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>
#include "Enums.h"

class Book {
private:
    int bookId;
    std::string title;
    std::string author;
    BookCategory category;
    BookFormat format;
    int totalCopies;
    int availableCopies;

public:
    Book();
    Book(int id, std::string t, std::string a, BookCategory cat, BookFormat fmt, int total);

    int getBookId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    BookCategory getCategory() const;
    BookFormat getFormat() const;
    int getTotalCopies() const;
    int getAvailableCopies() const;

    void setBookId(int id);
    void setTitle(std::string t);
    void setAuthor(std::string a);
    void setCategory(BookCategory cat);
    void setFormat(BookFormat fmt);
    void setTotalCopies(int total);
    void setAvailableCopies(int available);

    bool isAvailable() const;
    bool borrowCopy();
    void returnCopy();
    void displayBook() const;
};

#endif