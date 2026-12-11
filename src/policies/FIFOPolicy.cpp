#include "policies/FIFOPolicy.hpp"

#include <stdexcept>

void FIFOPolicy::onInsert(const Key& key) {
    // کلید تکراری نباید دوباره وارد شود (Cache این را تضمین می‌کند؛ این فقط احتیاط است).
    if (index.find(key) != index.end()) return;
    Node* node = list.pushFront(key);   // کلید جدید = تازه‌ترین
    index[key] = node;
}

void FIFOPolicy::onAccess(const Key&) {
    // عمداً خالی: در FIFO دسترسی، ترتیب را تغییر نمی‌دهد.
}

void FIFOPolicy::onRemove(const Key& key) {
    auto it = index.find(key);
    if (it == index.end()) return;      // کلید ناموجود: بدون تغییر
    list.remove(it->second);            // از لیست
    index.erase(it);                    // و از index
}

Key FIFOPolicy::evict() {
    Node* victim = list.back();         // قدیمی‌ترین
    if (victim == nullptr) {
        throw std::out_of_range("FIFOPolicy::evict() on empty policy");
    }
    Key key = victim->key;              // کلید را قبل از delete کپی کن
    index.erase(key);
    list.remove(victim);
    return key;
}

std::vector<Key> FIFOPolicy::order() const { return list.keysBackToFront(); }

void FIFOPolicy::clear() {
    index.clear();
    list.clear();
}

int FIFOPolicy::size() const { return list.size(); }

std::string FIFOPolicy::name() const { return "FIFO"; }

bool FIFOPolicy::checkInvariants() const {
    if (static_cast<int>(index.size()) != list.size()) return false;
    for (const Key& key : list.keysBackToFront()) {
        auto it = index.find(key);
        if (it == index.end()) return false;
        if (it->second->key != key) return false;
    }
    return true;
}