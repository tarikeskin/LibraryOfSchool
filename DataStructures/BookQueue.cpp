#include "BookQueue.h"
#include <iostream>

BookQueue::~BookQueue() {
    while (!isEmpty()) {
        std::string kitapAdi, yazar;
        dequeue(front->talepId, kitapAdi, yazar);
    }
}

void BookQueue::enqueue(const std::string& kitapAdi, const std::string& yazar) {
    lastTalepId++;
    QueueNode* newNode = new QueueNode(lastTalepId, kitapAdi, yazar);

    if (isEmpty()) {
        front = rear = newNode;
    }
    else {
        rear->next = newNode;
        rear = newNode;
    }
    size++;

    std::cout << "Talep ID: " << lastTalepId << " ile kaydedildi.\n";
}

void BookQueue::enqueueWithPriority(const std::string& kitapAdi, const std::string& yazar) {
    lastTalepId++;
    QueueNode* newNode = new QueueNode(lastTalepId, kitapAdi, yazar, 1); 

    if (isEmpty() || front->oncelik == 0) {
        newNode->next = front;
        front = newNode;
        if (rear == nullptr) rear = front;
    }
    else {
        QueueNode* current = front;
        while (current->next != nullptr && current->next->oncelik > 0) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
        if (newNode->next == nullptr) rear = newNode;
    }
    size++;

    std::cout << "Akademik talep ID: " << lastTalepId << " ile kaydedildi.\n";
}

bool BookQueue::dequeue(int talepId, std::string& kitapAdi, std::string& yazar) {
    if (isEmpty()) return false;

    QueueNode* current = front;
    QueueNode* prev = nullptr;

    while (current != nullptr && current->talepId != talepId) {
        prev = current;
        current = current->next;
    }

    if (current == nullptr) return false; 

    kitapAdi = current->kitapAdi;
    yazar = current->yazar;

    if (prev == nullptr) { 
        front = current->next;
        if (front == nullptr) rear = nullptr;
    }
    else {
        prev->next = current->next;
        if (prev->next == nullptr) rear = prev;
    }

    delete current;
    size--;
    return true;
}

void BookQueue::displayRequests() const {
    if (isEmpty()) {
        std::cout << "Talep listesi bos!\n";
        return;
    }

    QueueNode* current = front;
    std::cout << "\nTalep Listesi:\n";
    std::cout << "----------------------------------------\n";
    while (current != nullptr) {
        std::cout << "Talep ID: " << current->talepId
            << "\nKitap Adi: " << current->kitapAdi
            << "\nYazar: " << current->yazar
            << "\nOncelik: " << (current->oncelik > 0 ? "Akademik" : "Normal")
            << "\n----------------------------------------\n";
        current = current->next;
    }
}