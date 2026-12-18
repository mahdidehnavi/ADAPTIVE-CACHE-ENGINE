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

    void unlink(Node* n);           
    void insertAfterHead(Node* n);  

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    DoublyLinkedList(const DoublyLinkedList&)            = delete; 
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete; 

    Node* pushFront(const Key& key);  
    void  moveToFront(Node* n);       
    void  remove(Node* n);            

    Node* front() const;            
    Node* back() const;            

    int  size() const;
    bool empty() const;
    void clear();

    std::vector<Key> keysBackToFront() const;
};

#endif 