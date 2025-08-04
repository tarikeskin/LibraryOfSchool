#pragma once
#include "Book.h"
#include <string>
#include <vector>

struct BorrowRecord {
    Book* book;
    std::string borrowDate;
    std::string returnDate;
    bool isReturned;

    BorrowRecord(Book* b, const std::string& bDate)
        : book(b), borrowDate(bDate), isReturned(false) {
    }
};

class BookStack {
private:
    struct StackNode {
        Book* book;
        std::string borrowDate;
        std::string returnDate;
        StackNode* next;

        StackNode(Book* b, const std::string& bDate = "", const std::string& rDate = "")
            : book(b), borrowDate(bDate), returnDate(rDate), next(nullptr) {
        }
    };

    StackNode* top;
    int size;
    std::vector<BorrowRecord> records;

public:
    BookStack();
    ~BookStack();

    void push(Book* book, const std::string& borrowDate);
    Book* pop();
    bool isEmpty() const;
    void listBorrowedBooks() const;
    void listReturnedBooks() const;
    bool returnBook(int bookId, const std::string& returnDate);
    Book* peek() const;
    int getSize() const;
    bool isBookBorrowed(int bookId) const;
};