#include "BookRecommendationSystem.h"

void BookRecommendationSystem::addBook(Book* book) {
    if (!book) return;

    Category category = book->getCategory();
    categoryMap[category].push_back(book);
    updateCategoryRatings(category);
}

void BookRecommendationSystem::removeBook(Book* book) {
    if (!book) return;

    Category category = book->getCategory();
    auto& books = categoryMap[category];
    books.erase(std::remove(books.begin(), books.end(), book), books.end());
    updateCategoryRatings(category);
}

std::vector<Book*> BookRecommendationSystem::getRecommendations(Category category, int n) const {
    std::vector<Book*> recommendations;

    auto it = categoryMap.find(category);
    if (it == categoryMap.end()) {
        return recommendations;
    }

    recommendations = it->second;

    std::sort(recommendations.begin(), recommendations.end(),
        [](const Book* a, const Book* b) {
            return a->getAverageRating() > b->getAverageRating();
        });

    if (recommendations.size() > static_cast<size_t>(n)) {
        recommendations.resize(n);
    }

    return recommendations;
}

std::vector<Book*> BookRecommendationSystem::getTopRatedBooks(int n) const {
    std::vector<Book*> allBooks;

    for (const auto& pair : categoryMap) {
        allBooks.insert(allBooks.end(), pair.second.begin(), pair.second.end());
    }

    std::sort(allBooks.begin(), allBooks.end(),
        [](const Book* a, const Book* b) {
            return a->getAverageRating() > b->getAverageRating();
        });

    if (allBooks.size() > static_cast<size_t>(n)) {
        allBooks.resize(n);
    }

    return allBooks;
}

float BookRecommendationSystem::getCategoryAverageRating(Category category) const {
    auto it = categoryRatings.find(category);
    if (it == categoryRatings.end()) {
        return 0.0f;
    }
    return it->second;
}

void BookRecommendationSystem::updateCategoryRatings(Category category) {
    auto it = categoryMap.find(category);
    if (it == categoryMap.end()) {
        categoryRatings[category] = 0.0f;
        return;
    }

    const auto& books = it->second;
    if (books.empty()) {
        categoryRatings[category] = 0.0f;
        return;
    }

    float sum = 0.0f;
    int count = 0;
    for (const Book* book : books) {
        if (book->getRatings().size() > 0) {
            sum += book->getAverageRating();
            count++;
        }
    }

    categoryRatings[category] = count > 0 ? sum / count : 0.0f;
}