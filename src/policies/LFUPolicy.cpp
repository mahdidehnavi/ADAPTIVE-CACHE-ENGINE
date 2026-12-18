#include "policies/LFUPolicy.hpp"

#include <stdexcept>

void LFUPolicy::createBucket(int frequency) {
    if (buckets.find(frequency) == buckets.end()) {
        buckets.emplace(
            frequency,
            std::make_unique<DoublyLinkedList>()
        );
    }
}

void LFUPolicy::onInsert(const Key& key) {

    if (index.find(key) != index.end()) {
        return;
    }

    // frequncy 
    constexpr int initialFrequency = 1;

    createBucket(initialFrequency);

    Node* node = buckets.at(initialFrequency)->pushFront(key);

    index.emplace(
        key,
        NodeInfo{initialFrequency, node}
    );
}

void LFUPolicy::onAccess(const Key& key) {
    auto it = index.find(key);

    if (it == index.end()) {
        return;
    }

    int oldFrequency = it->second.frequency;
    Node* oldNode = it->second.node;

    auto bucketIt = buckets.find(oldFrequency);

    bucketIt->second->remove(oldNode);

    if (bucketIt->second->empty()) {
        buckets.erase(bucketIt);
    }

    int newFrequency = oldFrequency + 1;

    createBucket(newFrequency);

    Node* newNode = buckets.at(newFrequency)->pushFront(key);

    it->second = NodeInfo{newFrequency, newNode};
}

void LFUPolicy::onRemove(const Key& key) {
    auto it = index.find(key);

    if (it == index.end()) {
        return;
    }

    int frequency = it->second.frequency;
    Node* node = it->second.node;

    auto bucketIt = buckets.find(frequency);

    
    bucketIt->second->remove(node);

    index.erase(it);

    if (bucketIt->second->empty()) {
        buckets.erase(bucketIt);
    }
}

bool LFUPolicy::contains(const Key& key) const {
    return index.find(key) != index.end();
}



Key LFUPolicy::evict() {
    if (buckets.empty()) {
        throw std::out_of_range(
            "LFUPolicy::evict() on empty policy"
        );
    }

    auto bucketIt = buckets.begin();

    Node* victim = bucketIt->second->back();

    Key key = victim->key;

    index.erase(key);

    bucketIt->second->remove(victim);

    if (bucketIt->second->empty()) {
        buckets.erase(bucketIt);
    }

    return key;
}



std::vector<Key> LFUPolicy::order() const {
    std::vector<Key> result;

    result.reserve(index.size());

    for (const auto& [frequency, list] : buckets) {
        std::vector<Key> keys = list->keysBackToFront();

        result.insert(
            result.end(),
            keys.begin(),
            keys.end()
        );
    }

    return result;
}

int LFUPolicy::size() const {
    return static_cast<int>(index.size());
}

std::string LFUPolicy::name() const {
    return "LFU";
}
void LFUPolicy::clear() {
    index.clear();
    buckets.clear();
}

bool LFUPolicy::checkInvariants() const {
    int totalNodes = 0;

    for (const auto& [frequency, list] : buckets) {

        if (frequency <= 0) {
            return false;
        }

        if (list == nullptr || list->empty()) {
            return false;
        }

        totalNodes += list->size();

        Node* current = list->back();

        while (current != nullptr && current->prev != nullptr) {

            auto it = index.find(current->key);

            if (it == index.end()) {
                return false;
            }

            if (it->second.frequency != frequency) {
                return false;
            }

            if (it->second.node != current) {
                return false;
            }

            current = current->prev;
        }
    }

    return totalNodes == static_cast<int>(index.size());
}