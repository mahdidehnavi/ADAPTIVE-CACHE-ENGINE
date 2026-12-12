#ifndef DOUBLY_LINKED_LIST_HPP
#define DOUBLY_LINKED_LIST_HPP

#include <vector>
#include "cache/CacheEntry.hpp"

struct Node {
    Key   key;
    Node* prev;
    Node* next;

    explicit Node(const Key& k = Key()) : key(k), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
    Node* head;
    Node* tail;
    int count;

    void unlink(Node* n);           //جدا کردن n از لیست
    void insertAfterHead(Node* n);  // n را درست بعد از head می‌گذارد

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    // کپی ممنوع: دو لیست نباید گره‌های مشترک داشته باشند (double free)
    DoublyLinkedList(const DoublyLinkedList&)            = delete; //<<<<<<<<<<this
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete; //<<<<<<<<<<this

    Node* pushFront(const Key& key);  // گره‌ی جدید می‌سازد، جلوی لیست می‌گذارد و آدرسش را برمی‌گرداند
    void  moveToFront(Node* n);       // گره‌ی را به جلو می‌برد
    void  remove(Node* n);            // گره را از لیست جدا و delete می‌کند

    Node* front() const;              // اولین عنصر رو برمیگردونه
    Node* back() const;               // آخرین عنصر رو برمیگردونه

    int  size() const;
    bool empty() const;
    void clear();

    // کلید ها رو به ترتیب میریزه داخل وکتور
    std::vector<Key> keysBackToFront() const;
};

#endif /* DOUBLY_LINKED_LIST_HPP */