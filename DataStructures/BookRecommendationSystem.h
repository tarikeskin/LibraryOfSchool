#ifndef BOOK_RECOMMENDATION_SYSTEM_H
#define BOOK_RECOMMENDATION_SYSTEM_H

#include <unordered_map>
#include <vector>
#include <algorithm>
#include "Book.h"

class BookRecommendationSystem {
private:

    std::unordered_map<Category, std::vector<Book*>> categoryMap;

    
    std::unordered_map<Category, float> categoryRatings;

public:
    BookRecommendationSystem() = default;

   
    void addBook(Book* book);

   
    void removeBook(Book* book);

  
    std::vector<Book*> getRecommendations(Category category, int n = 5) const;

   
    std::vector<Book*> getTopRatedBooks(int n = 5) const;

   
    float getCategoryAverageRating(Category category) const;

    
    void updateCategoryRatings(Category category);
};

#endif 