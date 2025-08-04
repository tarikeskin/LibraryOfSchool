#pragma once
#include "Book.h"
#include <string>
#include <vector>
#include <ctime>

class BookTree {
private:
    struct TreeNode {
        Book* book;
        std::string borrowDate;
        TreeNode* left;
        TreeNode* right;

        TreeNode(Book* b, const std::string& date)
            : book(b), borrowDate(date), left(nullptr), right(nullptr) {
        }
    };

    TreeNode* root;

    
    void insertNode(TreeNode*& node, Book* book, const std::string& borrowDate);
    void clearTree(TreeNode* node);
    int calculateBorrowDays(const std::string& borrowDate) const;
    void generateBorrowDurationReport(TreeNode* node, std::vector<Book*>& lessThan30, std::vector<Book*>& moreThan30) const;
    void generatePublicationYearReport(TreeNode* node, std::vector<Book*>& before1950, std::vector<Book*>& after1950) const;
    void generateCombinedReport(TreeNode* node, std::vector<Book*>& result) const;
    void filterByPublisher(TreeNode* node, std::vector<Book*>& domestic, std::vector<Book*>& foreign) const;
    void filterByLanguage(TreeNode* node, std::vector<Book*>& turkish, std::vector<Book*>& english) const;
    void filterByPageCount(TreeNode* node, std::vector<Book*>& lessThan1000, std::vector<Book*>& moreThan1000) const;
    void filterByCategory(TreeNode* node, Category category, std::vector<Book*>& result) const;

public:
    BookTree() : root(nullptr) {}
    ~BookTree();

   
    void insert(Book* book, const std::string& borrowDate);
    void clear();

    
    void reportByBorrowDuration() const;
    void reportByPublicationYear() const;
    void reportCombined() const;  

    
    void filterAndListByPublisher() const;
    void filterAndListByLanguage() const;
    void filterAndListByPageCount() const;
    void filterAndListByCategory(Category category) const;
};