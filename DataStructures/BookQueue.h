#pragma once
#include "Book.h"
#include <string>

class BookQueue {
private:
    struct QueueNode {
        int talepId;
        std::string kitapAdi;
        std::string yazar;
        int oncelik;  
        QueueNode* next;

        QueueNode(int id, const std::string& ad, const std::string& yazarAd, int onc = 0)
            : talepId(id), kitapAdi(ad), yazar(yazarAd), oncelik(onc), next(nullptr) {
        }
    };

    QueueNode* front;
    QueueNode* rear;
    int size;
    int lastTalepId; 

public:
    BookQueue() : front(nullptr), rear(nullptr), size(0), lastTalepId(0) {}
    ~BookQueue();

   
    void enqueue(const std::string& kitapAdi, const std::string& yazar);
    void enqueueWithPriority(const std::string& kitapAdi, const std::string& yazar);
    bool dequeue(int talepId, std::string& kitapAdi, std::string& yazar);
    void displayRequests() const;
    bool isEmpty() const { return front == nullptr; }
    int getSize() const { return size; }
};