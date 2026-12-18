
#pragma once

#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "cache/CacheEntry.hpp"
#include "data_structures/DoublyLinkedList.hpp"
#include "policies/ReplacementPolicy.hpp"

class LFUPolicy : public ReplacementPolicy {
private:
    struct NodeInfo {
        int frequency;
        Node* node;
    };

    std::unordered_map<Key, NodeInfo> index;

    std::map<int, std::unique_ptr<DoublyLinkedList>> buckets;

    void createBucket(int frequency);

public:
    void onInsert(const Key& key) override;
    void onAccess(const Key& key) override;
    void onRemove(const Key& key) override;

    bool contains(const Key& key) const override;

    Key evict() override;

    std::vector<Key> order() const override;

    void clear() override;
    int size() const override;
    std::string name() const override;

    bool checkInvariants() const;
};
