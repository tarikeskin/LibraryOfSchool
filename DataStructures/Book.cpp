#include "Book.h"
#include <iostream>

Book::Book(int id, const std::string& title, const std::string& author,
    int pageCount, int publicationYear, Language lang, PublisherType pubType, const std::string& pub,
    Category cat)
    : id(id), title(title), author(author), pageCount(pageCount),
    publicationYear(publicationYear), isDamaged(false), timeStamp(time(0)),
    isRead(false), isInCollection(false), next(nullptr), prev(nullptr),
    language(lang), publisherType(pubType), publisher(pub), category(cat),
    averageRating(0.0f) {
}


int Book::getId() const { return id; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
int Book::getPageCount() const { return pageCount; }
int Book::getPublicationYear() const { return publicationYear; }
std::string Book::getDamageNote() const { return damageNote; }
bool Book::getIsDamaged() const { return isDamaged; }
time_t Book::getTimeStamp() const { return timeStamp; }
const std::vector<std::string>& Book::getComments() const { return comments; }
bool Book::getIsRead() const { return isRead; }
bool Book::getIsInCollection() const { return isInCollection; }
Language Book::getLanguage() const { return language; }
PublisherType Book::getPublisherType() const { return publisherType; }
std::string Book::getPublisher() const { return publisher; }

void Book::setTitle(const std::string& title) { this->title = title; }
void Book::setAuthor(const std::string& author) { this->author = author; }
void Book::setPageCount(int pageCount) { this->pageCount = pageCount; }
void Book::setPublicationYear(int year) { this->publicationYear = year; }
void Book::setDamageNote(const std::string& note) { this->damageNote = note; }
void Book::setIsDamaged(bool damaged) { this->isDamaged = damaged; }
void Book::setIsRead(bool read) { this->isRead = read; }
void Book::setIsInCollection(bool inCollection) { this->isInCollection = inCollection; }
void Book::setLanguage(Language lang) { this->language = lang; }
void Book::setPublisherType(PublisherType type) { this->publisherType = type; }
void Book::setPublisher(const std::string& pub) { this->publisher = pub; }

void Book::addComment(const std::string& comment) {
    comments.push_back(comment);
}

void Book::clearComments() {
    comments.clear();
}

void Book::addRating(int rating) {
    if (rating >= 1 && rating <= 5) {
        ratings.push_back(rating);
        updateAverageRating();
    }
}

void Book::updateAverageRating() {
    if (ratings.empty()) {
        averageRating = 0.0f;
        return;
    }

    float sum = 0.0f;
    for (int rating : ratings) {
        sum += rating;
    }
    averageRating = sum / ratings.size();
}

void Book::displayComments() const {
    if (comments.empty()) {
        std::cout << "Bu kitap icin henuz yorum yapilmamis.\n";
        return;
    }

    std::cout << "\nKitap Yorumlari:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& comment : comments) {
        std::cout << "- " << comment << "\n";
    }
    std::cout << "----------------------------------------\n";
}