#include "BookList.h"
#include <iostream>
#include <algorithm>

BookList::BookList() : head(nullptr), totalBooks(0) {}

BookList::~BookList() {
    while (head != nullptr) {
        Book* temp = head;
        head = head->next;
        delete temp;
    }
}

Book* BookList::addBook(int id, const std::string& name, const std::string& author,
    int pageCount, int publicationYear, Language lang, PublisherType pubType,
    const std::string& publisher, Category category) {

    if (!isIdUnique(id)) {
        std::cout << "Bu ID'ye sahip bir kitap zaten var!\n";
        return nullptr;
    }

    Book* newBook = new Book(id, name, author, pageCount, publicationYear, lang, pubType, publisher, category);
    newBook->next = head;
    head = newBook;
    totalBooks++;
    return newBook;
}

bool BookList::editBook(const std::string& name) {
    Book* current = head;
    bool found = false;

    while (current != nullptr) {
        if (current->getTitle() == name) {
            std::string newName, newAuthor, newPublisher;
            int newPageCount, newPublicationYear, langChoice, pubTypeChoice;

            std::cout << "Yeni ad (degistirmemek icin enter): ";
            std::getline(std::cin, newName);
            if (!newName.empty()) current->setTitle(newName);

            std::cout << "Yeni yazar (degistirmemek icin enter): ";
            std::getline(std::cin, newAuthor);
            if (!newAuthor.empty()) current->setAuthor(newAuthor);

            std::cout << "Yeni sayfa sayisi (degistirmemek icin 0): ";
            std::cin >> newPageCount;
            if (newPageCount > 0) current->setPageCount(newPageCount);

            std::cout << "Yeni yayin yili (degistirmemek icin 0): ";
            std::cin >> newPublicationYear;
            if (newPublicationYear > 0) current->setPublicationYear(newPublicationYear);

            std::cout << "Yeni dil (1: Turkce, 2: Ingilizce, 0: Degistirme): ";
            std::cin >> langChoice;
            if (langChoice == 1) current->setLanguage(Language::Turkish);
            else if (langChoice == 2) current->setLanguage(Language::English);

            std::cout << "Yeni yayinevi turu (1: Yerli, 2: Yabanci, 0: Degistirme): ";
            std::cin >> pubTypeChoice;
            if (pubTypeChoice == 1) current->setPublisherType(PublisherType::Domestic);
            else if (pubTypeChoice == 2) current->setPublisherType(PublisherType::Foreign);

            std::cin.ignore();
            std::cout << "Yeni yayinevi (degistirmemek icin enter): ";
            std::getline(std::cin, newPublisher);
            if (!newPublisher.empty()) current->setPublisher(newPublisher);

            found = true;
            std::cout << "Kitap bilgileri guncellendi!\n";
            break;
        }
        current = current->next;
    }

    if (!found) {
        std::cout << "Kitap bulunamadi!\n";
    }
    return found;
}

bool BookList::deleteBook(int id) {
    if (head == nullptr) return false;

    if (head->getId() == id) {
        Book* temp = head;
        head = head->next;
        delete temp;
        totalBooks--;
        return true;
    }

    Book* current = head;
    while (current->next != nullptr) {
        if (current->next->getId() == id) {
            Book* temp = current->next;
            current->next = current->next->next;
            delete temp;
            totalBooks--;
            return true;
        }
        current = current->next;
    }
    return false;
}

void BookList::listBooks() const {
    if (head == nullptr) {
        std::cout << "Kutuphanede kitap bulunmamaktadir!\n";
        return;
    }

    Book* current = head;
    while (current != nullptr) {
        std::cout << "\nKitap ID: " << current->getId()
            << "\nAd: " << current->getTitle()
            << "\nYazar: " << current->getAuthor()
            << "\nSayfa Sayisi: " << current->getPageCount()
            << "\nYayin Yili: " << current->getPublicationYear()
            << "\nDil: " << (current->getLanguage() == Language::Turkish ? "Turkce" : "Ingilizce")
            << "\nYayinevi Turu: " << (current->getPublisherType() == PublisherType::Domestic ? "Yerli" : "Yabanci")
            << "\nYayinevi: " << current->getPublisher()
            << "\nHasarli: " << (current->getIsDamaged() ? "Evet" : "Hayir")
            << "\n------------------------\n";
        current = current->next;
    }
}

Book* BookList::searchBook(int id) const {
    Book* current = head;
    while (current != nullptr) {
        if (current->getId() == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

Book* BookList::findBook(const std::string& title) const {
    Book* current = head;
    while (current != nullptr) {
        if (current->getTitle() == title) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

int BookList::getTotalBooks() const {
    return totalBooks;
}

void BookList::sortByPageCount() {
    if (head == nullptr || head->next == nullptr) return;

    std::vector<Book*> books;
    Book* current = head;
    while (current != nullptr) {
        books.push_back(current);
        current = current->next;
    }

    std::sort(books.begin(), books.end(),
        [](Book* a, Book* b) { return a->getPageCount() < b->getPageCount(); });

    head = books[0];
    for (size_t i = 0; i < books.size() - 1; i++) {
        books[i]->next = books[i + 1];
    }
    books[books.size() - 1]->next = nullptr;
}

std::vector<Book*> BookList::getOldestFiveBooks() const {
    std::vector<Book*> books;
    Book* current = head;
    while (current != nullptr) {
        books.push_back(current);
        current = current->next;
    }

    std::sort(books.begin(), books.end(),
        [](Book* a, Book* b) { return a->getPublicationYear() < b->getPublicationYear(); });

    books.resize(std::min(size_t(5), books.size()));
    return books;
}

bool BookList::addDamageNote(int id, const std::string& note) {
    Book* book = searchBook(id);
    if (book != nullptr) {
        book->setDamageNote(note);
        book->setIsDamaged(true);
        std::cout << "Hasar notu basariyla eklendi.\n";
        return true;
    }
    return false;
}

void BookList::listDamagedBooks() const {
    bool found = false;
    Book* current = head;

    std::cout << "\nHasarli Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    while (current != nullptr) {
        if (current->getIsDamaged()) {
            found = true;
            std::cout << "ID: " << current->getId()
                << "\nBaslik: " << current->getTitle()
                << "\nYazar: " << current->getAuthor()
                << "\nHasar Notu: " << current->getDamageNote()
                << "\n----------------------------------------\n";
        }
        current = current->next;
    }

    if (!found) {
        std::cout << "Hasarli kitap bulunmamaktadir.\n";
    }
}

bool BookList::isIdUnique(int id) const {
    Book* current = head;
    while (current != nullptr) {
        if (current->getId() == id) {
            return false;
        }
        current = current->next;
    }
    return true;
}