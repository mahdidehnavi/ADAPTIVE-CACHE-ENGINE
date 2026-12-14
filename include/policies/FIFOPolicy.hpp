#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "cache/CacheEntry.hpp"
#include "data_structures/DoublyLinkedList.hpp"
#include "policies/ReplacementPolicy.hpp"

class FIFOPolicy : public ReplacementPolicy {
    DoublyLinkedList               list;
    std::unordered_map<Key, Node*> index;

public:
    void onInsert(const Key& key) override;
    void onAccess(const Key& key) override;
    void onRemove(const Key& key) override;
    Key  evict() override;

    bool contains(const Key& key) const override;
    
    std::vector<Key> order() const override;

    void        clear() override;
    int         size() const override;
    std::string name() const override;

    // برای تست: آیا لیست و index با هم هماهنگ‌اند؟
    bool checkInvariants() const;
};
