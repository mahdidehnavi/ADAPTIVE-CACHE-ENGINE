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