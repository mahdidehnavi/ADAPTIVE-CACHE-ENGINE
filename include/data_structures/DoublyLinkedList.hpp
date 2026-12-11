#ifndef DOUBLY_LINKED_LIST_HPP
#define DOUBLY_LINKED_LIST_HPP

#include <vector>
#include "cache/CacheEntry.hpp"

// یک گره‌ی لیست. prev و next همیشه معتبرند (به خاطر گره‌های نگهبان).
struct Node {
    Key   key;
    Node* prev;
    Node* next;

    explicit Node(const Key& k = Key()) : key(k), prev(nullptr), next(nullptr) {}
};

// لیست پیوندی دوطرفه با دو گره‌ی نگهبان (head و tail) که داده ندارند.
//
//   [head] <-> [تازه‌ترین] <-> ... <-> [قدیمی‌ترین] <-> [tail]
//
// قرارداد: «جلو» = تازه‌ترین، «عقب» = قدیمی‌ترین (قربانی بعدی).
// همه‌ی عملیات O(1) هستند، به‌جز clear / destructor / keysBackToFront که O(n) هستند.
class DoublyLinkedList {
    Node* head;   // نگهبان ابتدا
    Node* tail;   // نگهبان انتها
    int count;  // تعداد گره‌های واقعی (بدون نگهبان‌ها)

    void unlink(Node* n);           // n را از لیست جدا می‌کند (delete نمی‌کند)
    void insertAfterHead(Node* n);  // n را درست بعد از head می‌گذارد

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    // کپی ممنوع: دو لیست نباید گره‌های مشترک داشته باشند (double free)
    DoublyLinkedList(const DoublyLinkedList&)            = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    Node* pushFront(const Key& key);  // گره‌ی جدید می‌سازد، جلوی لیست می‌گذارد و آدرسش را برمی‌گرداند
    void  moveToFront(Node* n);       // گره‌ی موجود را به جلو می‌برد
    void  remove(Node* n);            // گره را از لیست جدا و delete می‌کند

    Node* front() const;              // تازه‌ترین؛ nullptr اگر خالی
    Node* back() const;               // قدیمی‌ترین؛ nullptr اگر خالی

    int  size() const;
    bool empty() const;
    void clear();

    // کلیدها از قدیمی‌ترین (عقب) تا تازه‌ترین (جلو)
    std::vector<Key> keysBackToFront() const;
};

#endif /* DOUBLY_LINKED_LIST_HPP */