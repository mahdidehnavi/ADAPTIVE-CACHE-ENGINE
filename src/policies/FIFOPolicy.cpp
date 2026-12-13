#include "policies/FIFOPolicy.hpp"

#include <stdexcept>

void FIFOPolicy::onInsert(const Key& key) { // Get

    if (index.find(key) != index.end()) return;
    Node* node = list.pushFront(key);
    index[key] = node;
}

void FIFOPolicy::onAccess(const Key&) {

}

bool FIFOPolicy::contains(const Key& key) const {
    return index.find(key) != index.end();
}

void FIFOPolicy::onRemove(const Key& key) { // Put
    auto it = index.find(key);
    if (it == index.end()) return;
    list.remove(it->second);
    index.erase(it);      
}

Key FIFOPolicy::evict() { // Put پر
    Node* victim = list.back();
    if (victim == nullptr) {
        throw std::out_of_range("FIFOPolicy::evict() on empty policy");
    }
    Key key = victim->key;
    index.erase(key);
    list.remove(victim);
    return key;
}


std::vector<Key> FIFOPolicy::order() const { return list.keysBackToFront(); }

void FIFOPolicy::clear() { index.clear(); list.clear(); }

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