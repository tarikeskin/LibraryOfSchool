#pragma once
#include "Book.h"
#include <vector>

class BookList {
private:
    Book* head;
    int totalBooks;

public:
    BookList();
    ~BookList();

   
    Book* addBook(int id, const std::string& name, const std::string& author,
        int pageCount, int publicationYear, Language lang = Language::Turkish,
        PublisherType pubType = PublisherType::Domestic, const std::string& publisher = "",
        Category category = Category::Fiction);
    Book* findBook(const std::string& title) const;
    bool editBook(const std::string& name);
    bool deleteBook(int id);
    void listBooks() const;
    Book* searchBook(int id) const;
    int getTotalBooks() const;
    void sortByPageCount();
    std::vector<Book*> getOldestFiveBooks() const;
    bool addDamageNote(int id, const std::string& note);
    void listDamagedBooks() const;
    Book* getHead() const { return head; }

private:
    
    bool isIdUnique(int id) const;
};