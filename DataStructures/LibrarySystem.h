#pragma once
#include "BookList.h"
#include "BookStack.h"
#include "CircularList.h"
#include "BookQueue.h"
#include "BookTree.h"
#include "BookRecommendationSystem.h"
#include <string>

std::string getCurrentDate();

class LibrarySystem {
private:
    BookList bookList;
    BookStack borrowStack;
    CircularList reportList;
    BookQueue requestQueue;
    BookTree bookTree;
    BookRecommendationSystem recommendationSystem;

public:
    LibrarySystem();
    void run();
    int showMainMenu();

private:
    void initializeDefaultBooks();
    void staffMenu();
    void userMenu();
    void staffQueueMenu();
    void userQueueMenu();
    void addComment();          
    void listComments();         
    void rateBook();           
};