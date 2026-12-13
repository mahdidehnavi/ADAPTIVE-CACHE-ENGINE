#include "policies/LRUPolicy.hpp"

#include <stdexcept>

void LRUPolicy::onInsert(const Key& key) { // Get
    auto it = index.find(key);
    if (it != index.end()) {            // احتیاط: کلید تکراری را مثل یک دسترسی حساب کن
        list.moveToFront(it->second);
        return;
    }
    Node* node = list.pushFront(key);
    index[key] = node;
}

void LRUPolicy::onAccess(const Key& key) {
    auto it = index.find(key);
    if (it == index.end()) return;      // کلید ناموجود: ترتیب نباید تغییر کند
    list.moveToFront(it->second);       // تفاوت اصلی با FIFO همین یک خط است
}

void LRUPolicy::onRemove(const Key& key) { // Put
    auto it = index.find(key);
    if (it == index.end()) return;
    list.remove(it->second);
    index.erase(it);
}

Key LRUPolicy::evict() { // Put پر
    Node* victim = list.back();         // LRU: کم‌استفاده‌ترین
    if (victim == nullptr) {
        throw std::out_of_range("LRUPolicy::evict() on empty policy");
    }
    Key key = victim->key;
    index.erase(key);
    list.remove(victim);
    return key;
}

bool LRUPolicy::contains(const Key& key) const {
    return index.find(key) != index.end();
}

std::vector<Key> LRUPolicy::order() const { return list.keysBackToFront(); }

void LRUPolicy::clear() {
    index.clear();
    list.clear();
}

int LRUPolicy::size() const { return list.size(); }

std::string LRUPolicy::name() const { return "LRU"; }

bool LRUPolicy::checkInvariants() const {
    if (static_cast<int>(index.size()) != list.size()) return false;
    for (const Key& key : list.keysBackToFront()) {
        auto it = index.find(key);
        if (it == index.end()) return false;
        if (it->second->key != key) return false;
    }
    return true;
}