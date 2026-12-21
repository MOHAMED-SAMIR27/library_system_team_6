/*
 * Team Members:
 *1.Abdallah mohamed besher 78250143
*2.Abdelrhman ezzat 78250131 
*3.Mohamed samir 78250224
*4.Mohamed hassan hosny 78250217
*5.Mohamed hosny ismael 78250218
 */

#ifndef READINGLIST_H
#define READINGLIST_H

#include <iostream>
#include <string>

using namespace std;

class Member;
class Book;

class ReadingList {
private:
    int listId;
    string listName;
    Member* owner;
    Book** books;
    int bookCount;
    int bookCapacity;

    void expand();

public:
    ReadingList();
    ReadingList(int listId, const string& listName, Member* owner);
    ReadingList(const ReadingList& other);
    ReadingList& operator=(const ReadingList& other);
    ~ReadingList();

    bool addBook(Book* book);
    bool removeBook(Book* book);
    bool contains(const Book* book) const;

    ReadingList& operator+=(Book* book);
    ReadingList& operator-=(Book* book);

    int getListId() const;
    string getListName() const;
    Member* getOwner() const;
    int getBookCount() const;
    int getBookCapacity() const;
    Book* getBookAt(int index) const;

    void setListId(int listId);
    void setListName(const string& listName);
    void setOwner(Member* owner);

    friend ostream& operator<<(ostream& out, const ReadingList& list);
};

#endif
