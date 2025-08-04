#include "CircularList.h"
#include <iostream>

CircularList::CircularList() : last(nullptr), size(0) {}

CircularList::~CircularList() {
    if (isEmpty()) return;

    ReportNode* current = last->next;
    last->next = nullptr;  

    while (current != nullptr) {
        ReportNode* temp = current;
        current = current->next;
        delete temp;
    }
}

void CircularList::insertBook(Book* book, const std::string& borrowDate, const std::string& returnDate) {
    ReportNode* newNode = new ReportNode(book, borrowDate, returnDate);

    if (isEmpty()) {
        newNode->next = newNode; 
        last = newNode;
    }
    else {
        newNode->next = last->next;  
        last->next = newNode;        
        last = newNode;              
    }
    size++;
}

void CircularList::generateBorrowReport() const {
    if (isEmpty()) {
        std::cout << "No borrowed books to report!\n";
        return;
    }

    ReportNode* current = last->next;  
    do {
        if (!current->borrowDate.empty()) {
            std::cout << "\nBook ID: " << current->book->getId()
                << "\nTitle: " << current->book->getTitle()
                << "\nAuthor: " << current->book->getAuthor()
                << "\nBorrow Date: " << current->borrowDate;
            if (!current->returnDate.empty()) {
                std::cout << "\nReturn Date: " << current->returnDate;
            }
            std::cout << "\n------------------------\n";
        }
        current = current->next;
    } while (current != last->next);
}

void CircularList::generateReturnReport() const {
    if (isEmpty()) {
        std::cout << "No returned books to report!\n";
        return;
    }

    ReportNode* current = last->next;  
    do {
        if (!current->returnDate.empty()) {
            std::cout << "\nBook ID: " << current->book->getId()
                << "\nTitle: " << current->book->getTitle()
                << "\nAuthor: " << current->book->getAuthor()
                << "\nBorrow Date: " << current->borrowDate
                << "\nReturn Date: " << current->returnDate
                << "\n------------------------\n";
        }
        current = current->next;
    } while (current != last->next);
}

void CircularList::listAvailableBooks() const {
    if (isEmpty()) {
        std::cout << "No books in the system!\n";
        return;
    }

    ReportNode* current = last->next; 
    do {
        if (current->borrowDate.empty()) {  
            std::cout << "\nBook ID: " << current->book->getId()
                << "\nTitle: " << current->book->getTitle()
                << "\nAuthor: " << current->book->getAuthor()
                << "\nPage Count: " << current->book->getPageCount()
                << "\nPublication Year: " << current->book->getPublicationYear()
                << "\n------------------------\n";
        }
        current = current->next;
    } while (current != last->next);
}

bool CircularList::isEmpty() const {
    return last == nullptr;
}

int CircularList::getSize() const {
    return size;
}