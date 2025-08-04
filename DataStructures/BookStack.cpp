#include "BookStack.h"
#include <iostream>

BookStack::BookStack() : top(nullptr), size(0) {}

BookStack::~BookStack() {
    while (!isEmpty()) {
        pop();
    }
}

void BookStack::push(Book* book, const std::string& borrowDate) {
    StackNode* newNode = new StackNode(book, borrowDate);
    newNode->next = top;
    top = newNode;
    size++;
}

Book* BookStack::pop() {
    if (isEmpty()) {
        return nullptr;
    }

    StackNode* temp = top;
    Book* book = temp->book;
    top = top->next;
    delete temp;
    size--;
    return book;
}

bool BookStack::isEmpty() const {
    return top == nullptr;
}

void BookStack::listBorrowedBooks() const {
    if (isEmpty()) {
        std::cout << "No borrowed books in the system!\n";
        return;
    }

    StackNode* current = top;
    while (current != nullptr) {
        if (current->returnDate.empty()) {
            std::cout << "\nBook ID: " << current->book->getId()
                << "\nTitle: " << current->book->getTitle()
                << "\nBorrow Date: " << current->borrowDate
                << "\n------------------------\n";
        }
        current = current->next;
    }
}

void BookStack::listReturnedBooks() const {
    if (isEmpty()) {
        std::cout << "No returned books in the system!\n";
        return;
    }

    StackNode* current = top;
    while (current != nullptr) {
        if (!current->returnDate.empty()) {
            std::cout << "\nBook ID: " << current->book->getId()
                << "\nTitle: " << current->book->getTitle()
                << "\nBorrow Date: " << current->borrowDate
                << "\nReturn Date: " << current->returnDate
                << "\n------------------------\n";
        }
        current = current->next;
    }
}

bool BookStack::returnBook(int bookId, const std::string& returnDate) {
    StackNode* current = top;
    while (current != nullptr) {
        if (current->book->getId() == bookId && current->returnDate.empty()) {
            current->returnDate = returnDate;
            return true;
        }
        current = current->next;
    }
    return false;
}

Book* BookStack::peek() const {
    if (isEmpty()) {
        return nullptr;
    }
    return top->book;
}

int BookStack::getSize() const {
    return size;
}

bool BookStack::isBookBorrowed(int bookId) const {
    for (const auto& record : records) {
        if (record.book->getId() == bookId && !record.isReturned) {
            return true;
        }
    }
    return false;
}