#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <vector>
#include <ctime>

enum class Language { Turkish, English };
enum class PublisherType { Domestic, Foreign };
enum class Category {
    Fiction,
    NonFiction,
    Science,
    History,
    Philosophy,
    Literature,
    Academic
};

class Book {
private:
    int id;
    std::string title;
    std::string author;
    int pageCount;
    int publicationYear;
    std::string damageNote;
    bool isDamaged;
    time_t timeStamp;
    std::vector<std::string> comments;  
    bool isRead;                       
    bool isInCollection;                
    Language language;
    PublisherType publisherType;
    std::string publisher;
    Category category;
    std::vector<int> ratings;  
    float averageRating;

public:
    Book(int id, const std::string& title, const std::string& author,
        int pageCount, int publicationYear, Language lang = Language::Turkish,
        PublisherType pubType = PublisherType::Domestic, const std::string& pub = "",
        Category cat = Category::Fiction);

    
    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    int getPageCount() const;
    int getPublicationYear() const;
    std::string getDamageNote() const;
    bool getIsDamaged() const;
    time_t getTimeStamp() const;
    const std::vector<std::string>& getComments() const;
    bool getIsRead() const;
    bool getIsInCollection() const;
    Language getLanguage() const;
    PublisherType getPublisherType() const;
    std::string getPublisher() const;
    Category getCategory() const { return category; }
    float getAverageRating() const { return averageRating; }
    const std::vector<int>& getRatings() const { return ratings; }

    
    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setPageCount(int pageCount);
    void setPublicationYear(int year);
    void setDamageNote(const std::string& note);
    void setIsDamaged(bool damaged);
    void setIsRead(bool read);
    void setIsInCollection(bool inCollection);
    void setLanguage(Language lang);
    void setPublisherType(PublisherType type);
    void setPublisher(const std::string& pub);
    void setCategory(Category cat) { category = cat; }

    // Yeni fonksiyonlar
    void addComment(const std::string& comment);
    void clearComments();
    void addRating(int rating);  
    void updateAverageRating();
    void displayComments() const;  

    Book* next; 
    Book* prev;  
};

#endif 