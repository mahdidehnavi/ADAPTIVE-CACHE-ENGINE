#include "data_structures/DoublyLinkedList.hpp"

DoublyLinkedList::DoublyLinkedList()
    : head(new Node()), tail(new Node()), count(0) {
    head->next = tail;
    tail->prev = head;
}

DoublyLinkedList::~DoublyLinkedList() {
    clear();
    delete head;
    delete tail;
}

// --- توابع کمکی خصوصی ---

void DoublyLinkedList::unlink(Node* n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->prev = nullptr;
    n->next = nullptr;
}

void DoublyLinkedList::insertAfterHead(Node* n) {
    n->prev = head;
    n->next = head->next;
    head->next->prev = n;
    head->next = n;
}

// --- عملیات عمومی ---

Node* DoublyLinkedList::pushFront(const Key& key) {
    Node* n = new Node(key);
    insertAfterHead(n);
    ++count;
    return n;
}

void DoublyLinkedList::moveToFront(Node* n) {
    if (n == nullptr) return;
    unlink(n);
    insertAfterHead(n);
}

void DoublyLinkedList::remove(Node* n) {
    if (n == nullptr) return;
    unlink(n);
    delete n;
    --count;
}

Node* DoublyLinkedList::front() const {
    return count == 0 ? nullptr : head->next;
}

Node* DoublyLinkedList::back() const {
    return count == 0 ? nullptr : tail->prev;
}

int  DoublyLinkedList::size()  const { return count; }
bool DoublyLinkedList::empty() const { return count == 0; }

void DoublyLinkedList::clear() {
    Node* cur = head->next;
    while (cur != tail) {
        Node* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head->next = tail;
    tail->prev = head;
    count = 0;
}

std::vector<Key> DoublyLinkedList::keysBackToFront() const {
    std::vector<Key> keys;
    keys.reserve(count);
    for (Node* cur = tail->prev; cur != head; cur = cur->prev) {
        keys.push_back(cur->key);
    }
    return keys;
}