#pragma once
#include "Book.h"
#include <string>

class CircularList {
private:
    struct ReportNode {
        Book* book;
        std::string borrowDate;
        std::string returnDate;
        ReportNode* next;

        ReportNode(Book* b, const std::string& bDate = "", const std::string& rDate = "")
            : book(b), borrowDate(bDate), returnDate(rDate), next(nullptr) {
        }
    };

    ReportNode* last;
    int size;

public:
    CircularList();
    ~CircularList();

    void insertBook(Book* book, const std::string& borrowDate = "", const std::string& returnDate = "");
    void generateBorrowReport() const;
    void generateReturnReport() const;
    void listAvailableBooks() const;
    bool isEmpty() const;
    int getSize() const;
};