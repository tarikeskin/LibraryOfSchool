#include "BookTree.h"
#include <iostream>
#include <sstream>
#include <iomanip>

BookTree::~BookTree() {
    clearTree(root);
}

void BookTree::clearTree(TreeNode* node) {
    if (node != nullptr) {
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }
}

void BookTree::clear() {
    clearTree(root);
    root = nullptr;
}

void BookTree::insertNode(TreeNode*& node, Book* book, const std::string& borrowDate) {
    if (node == nullptr) {
        node = new TreeNode(book, borrowDate);
    }
    else if (book->getId() < node->book->getId()) {
        insertNode(node->left, book, borrowDate);
    }
    else {
        insertNode(node->right, book, borrowDate);
    }
}

void BookTree::insert(Book* book, const std::string& borrowDate) {
    insertNode(root, book, borrowDate);
}

int BookTree::calculateBorrowDays(const std::string& borrowDate) const {
    std::istringstream iss(borrowDate);
    std::string token;
    std::vector<int> date;

    while (std::getline(iss, token, '-')) {
        date.push_back(std::stoi(token));
    }

    std::time_t now = std::time(nullptr);
    std::tm borrow_tm = {};
    borrow_tm.tm_year = date[0] - 1900;
    borrow_tm.tm_mon = date[1] - 1;
    borrow_tm.tm_mday = date[2];

    std::time_t borrow_time = std::mktime(&borrow_tm);
    return static_cast<int>(std::difftime(now, borrow_time) / (60 * 60 * 24));
}

void BookTree::generateBorrowDurationReport(TreeNode* node, std::vector<Book*>& lessThan30, std::vector<Book*>& moreThan30) const {
    if (node != nullptr) {
        generateBorrowDurationReport(node->left, lessThan30, moreThan30);

        int days = calculateBorrowDays(node->borrowDate);
        if (days < 30) {
            lessThan30.push_back(node->book);
        }
        else {
            moreThan30.push_back(node->book);
        }

        generateBorrowDurationReport(node->right, lessThan30, moreThan30);
    }
}

void BookTree::reportByBorrowDuration() const {
    std::vector<Book*> lessThan30, moreThan30;
    generateBorrowDurationReport(root, lessThan30, moreThan30);

    std::cout << "\n30 Günden Az Süredir Ödünç Alınan Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : lessThan30) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\n----------------------------------------\n";
    }

    std::cout << "\n30 Günden Fazla Süredir Ödünç Alınan Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : moreThan30) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\n----------------------------------------\n";
    }
}

void BookTree::generatePublicationYearReport(TreeNode* node, std::vector<Book*>& before1950, std::vector<Book*>& after1950) const {
    if (node != nullptr) {
        generatePublicationYearReport(node->left, before1950, after1950);

        if (node->book->getPublicationYear() < 1950) {
            before1950.push_back(node->book);
        }
        else {
            after1950.push_back(node->book);
        }

        generatePublicationYearReport(node->right, before1950, after1950);
    }
}

void BookTree::reportByPublicationYear() const {
    std::vector<Book*> before1950, after1950;
    generatePublicationYearReport(root, before1950, after1950);

    std::cout << "\n1950 Öncesi Basılan Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : before1950) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\nBasım Yılı: " << book->getPublicationYear()
            << "\n----------------------------------------\n";
    }

    std::cout << "\n1950 ve Sonrası Basılan Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : after1950) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\nBasım Yılı: " << book->getPublicationYear()
            << "\n----------------------------------------\n";
    }
}

void BookTree::generateCombinedReport(TreeNode* node, std::vector<Book*>& result) const {
    if (node != nullptr) {
        generateCombinedReport(node->left, result);

        if (node->book->getPublicationYear() < 1950 && calculateBorrowDays(node->borrowDate) > 30) {
            result.push_back(node->book);
        }

        generateCombinedReport(node->right, result);
    }
}

void BookTree::reportCombined() const {
    std::vector<Book*> result;
    generateCombinedReport(root, result);

    std::cout << "\n1950 Öncesi Basılan ve 30 Günü Aşan Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : result) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\nBasım Yılı: " << book->getPublicationYear()
            << "\n----------------------------------------\n";
    }
}

void BookTree::filterByPublisher(TreeNode* node, std::vector<Book*>& domestic, std::vector<Book*>& foreign) const {
    if (node != nullptr) {
        filterByPublisher(node->left, domestic, foreign);

        if (node->book->getTitle().find("Türk") != std::string::npos) {
            domestic.push_back(node->book);
        }
        else {
            foreign.push_back(node->book);
        }

        filterByPublisher(node->right, domestic, foreign);
    }
}

void BookTree::filterAndListByPublisher() const {
    std::vector<Book*> domestic, foreign;
    filterByPublisher(root, domestic, foreign);

    std::cout << "\nYerli Yayınevi Kitapları:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : domestic) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\n----------------------------------------\n";
    }

    std::cout << "\nYabancı Yayınevi Kitapları:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : foreign) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\n----------------------------------------\n";
    }
}

void BookTree::filterByLanguage(TreeNode* node, std::vector<Book*>& turkish, std::vector<Book*>& english) const {
    if (node != nullptr) {
        filterByLanguage(node->left, turkish, english);

        if (node->book->getTitle().find("English") != std::string::npos) {
            english.push_back(node->book);
        }
        else {
            turkish.push_back(node->book);
        }

        filterByLanguage(node->right, turkish, english);
    }
}

void BookTree::filterAndListByLanguage() const {
    std::vector<Book*> turkish, english;
    filterByLanguage(root, turkish, english);

    std::cout << "\nTürkçe Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : turkish) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\n----------------------------------------\n";
    }

    std::cout << "\nİngilizce Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : english) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\n----------------------------------------\n";
    }
}

void BookTree::filterByPageCount(TreeNode* node, std::vector<Book*>& lessThan1000, std::vector<Book*>& moreThan1000) const {
    if (node != nullptr) {
        filterByPageCount(node->left, lessThan1000, moreThan1000);

        if (node->book->getPageCount() < 1000) {
            lessThan1000.push_back(node->book);
        }
        else {
            moreThan1000.push_back(node->book);
        }

        filterByPageCount(node->right, lessThan1000, moreThan1000);
    }
}

void BookTree::filterAndListByPageCount() const {
    std::vector<Book*> lessThan1000, moreThan1000;
    filterByPageCount(root, lessThan1000, moreThan1000);

    std::cout << "\n1000 Sayfadan Az Olan Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : lessThan1000) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\nSayfa Sayısı: " << book->getPageCount()
            << "\n----------------------------------------\n";
    }

    std::cout << "\n1000 ve Üzeri Sayfalı Kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : moreThan1000) {
        std::cout << "ID: " << book->getId()
            << "\nBaşlık: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\nSayfa Sayısı: " << book->getPageCount()
            << "\n----------------------------------------\n";
    }
}

void BookTree::filterByCategory(TreeNode* node, Category category, std::vector<Book*>& result) const {
    if (node == nullptr) return;

    filterByCategory(node->left, category, result);

    if (node->book->getCategory() == category) {
        result.push_back(node->book);
    }

    filterByCategory(node->right, category, result);
}

void BookTree::filterAndListByCategory(Category category) const {
    std::vector<Book*> categoryBooks;
    filterByCategory(root, category, categoryBooks);

    if (categoryBooks.empty()) {
        std::cout << "\nBu kategoride kitap bulunamadi!\n";
        return;
    }

    std::cout << "\nSeçilen kategorideki kitaplar:\n";
    std::cout << "----------------------------------------\n";
    for (const auto& book : categoryBooks) {
        std::cout << "ID: " << book->getId()
            << "\nBaslik: " << book->getTitle()
            << "\nYazar: " << book->getAuthor()
            << "\nSayfa Sayisi: " << book->getPageCount()
            << "\nYayin Yili: " << book->getPublicationYear()
            << "\n----------------------------------------\n";
    }
}