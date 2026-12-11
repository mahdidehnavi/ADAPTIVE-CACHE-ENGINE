#include <string>
#include <vector>
#include "TestUtil.hpp"
#include "data_structures/DoublyLinkedList.hpp"

using Keys = std::vector<Key>;

static void testEmptyList() {
    DoublyLinkedList list;
    CHECK(list.size() == 0);
    CHECK(list.empty());
    CHECK(list.front() == nullptr);
    CHECK(list.back() == nullptr);
    CHECK(list.keysBackToFront().empty());
}

static void testPushFrontOrder() {
    DoublyLinkedList list;
    list.pushFront("A");
    list.pushFront("B");
    list.pushFront("C");
    CHECK(list.size() == 3);
    CHECK(list.front()->key == "C");   // تازه‌ترین
    CHECK(list.back()->key == "A");    // قدیمی‌ترین
    CHECK((list.keysBackToFront() == Keys{"A", "B", "C"}));
}

static void testMoveToFront() {
    DoublyLinkedList list;
    Node* a = list.pushFront("A");
    list.pushFront("B");
    list.pushFront("C");

    list.moveToFront(a);               // از عقب به جلو
    CHECK((list.keysBackToFront() == Keys{"B", "C", "A"}));
    CHECK(list.size() == 3);           // اندازه تغییر نمی‌کند

    list.moveToFront(a);               // گره‌ای که از قبل جلوست
    CHECK((list.keysBackToFront() == Keys{"B", "C", "A"}));
}

static void testMoveMiddleToFront() {
    DoublyLinkedList list;
    list.pushFront("A");
    Node* b = list.pushFront("B");
    list.pushFront("C");

    list.moveToFront(b);               // از وسط
    CHECK((list.keysBackToFront() == Keys{"A", "C", "B"}));
}

static void testRemoveBackMiddleFront() {
    DoublyLinkedList list;
    Node* a = list.pushFront("A");
    Node* b = list.pushFront("B");
    Node* c = list.pushFront("C");
    Node* d = list.pushFront("D");     // ترتیب از عقب: A B C D

    list.remove(b);                    // وسط
    CHECK((list.keysBackToFront() == Keys{"A", "C", "D"}));
    list.remove(a);                    // عقب
    CHECK((list.keysBackToFront() == Keys{"C", "D"}));
    CHECK(list.back()->key == "C");
    list.remove(d);                    // جلو
    CHECK((list.keysBackToFront() == Keys{"C"}));
    CHECK(list.front() == list.back());
    list.remove(c);                    // آخرین گره
    CHECK(list.empty());
    CHECK(list.front() == nullptr);
    CHECK(list.back() == nullptr);
}

static void testReuseAfterEmpty() {
    DoublyLinkedList list;
    Node* a = list.pushFront("A");
    list.remove(a);
    list.pushFront("X");
    list.pushFront("Y");
    CHECK(list.size() == 2);
    CHECK((list.keysBackToFront() == Keys{"X", "Y"}));
}

static void testSingleElementMoveToFront() {
    DoublyLinkedList list;
    Node* a = list.pushFront("A");
    list.moveToFront(a);
    CHECK(list.size() == 1);
    CHECK(list.front() == list.back());
    CHECK((list.keysBackToFront() == Keys{"A"}));
}

static void testClear() {
    DoublyLinkedList list;
    for (int i = 0; i < 100; ++i) list.pushFront(std::to_string(i));
    CHECK(list.size() == 100);
    list.clear();
    CHECK(list.size() == 0);
    CHECK(list.empty());
    list.pushFront("A");               // بعد از clear هنوز قابل استفاده است
    CHECK((list.keysBackToFront() == Keys{"A"}));
}

static void testNullptrIsIgnored() {
    DoublyLinkedList list;
    list.pushFront("A");
    list.remove(nullptr);
    list.moveToFront(nullptr);
    CHECK(list.size() == 1);
}

int main() {
    testEmptyList();
    testPushFrontOrder();
    testMoveToFront();
    testMoveMiddleToFront();
    testRemoveBackMiddleFront();
    testReuseAfterEmpty();
    testSingleElementMoveToFront();
    testClear();
    testNullptrIsIgnored();
    return testResult();
}