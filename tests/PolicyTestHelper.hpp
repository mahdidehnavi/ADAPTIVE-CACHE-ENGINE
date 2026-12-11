#ifndef POLICY_TEST_HELPER_HPP
#define POLICY_TEST_HELPER_HPP

#include <unordered_map>
#include "cache/CacheEntry.hpp"
#include "policies/ReplacementPolicy.hpp"

// یک «کش کوچک» فقط برای تست سیاست‌ها.
// همان کاری را می‌کند که Cache اصلی قرار است بکند:
//   - داده‌ها و ظرفیت و آمار پیش خود کش است
//   - ترتیب پیش سیاست است
// به این ترتیب می‌توانیم FIFO و LRU را بدون نیاز به Cache واقعی تست کنیم.
class MiniCache {
    ReplacementPolicy&           policy;
    int                          capacity;
    std::unordered_map<Key, int> data;

public:
    int hits = 0;
    int misses = 0;
    int evictions = 0;
    Key lastEvicted;

    MiniCache(ReplacementPolicy& p, int cap) : policy(p), capacity(cap) {}

    void put(const Key& key, int value) {
        auto it = data.find(key);
        if (it != data.end()) {                 // کلید موجود: فقط مقدار عوض می‌شود
            it->second = value;
            policy.onAccess(key);
            return;
        }
        if (static_cast<int>(data.size()) == capacity) {   // کش پر است: اول حذف
            Key victim = policy.evict();
            data.erase(victim);
            ++evictions;
            lastEvicted = victim;
        }
        data[key] = value;
        policy.onInsert(key);
    }

    bool get(const Key& key, int* out = nullptr) {
        auto it = data.find(key);
        if (it == data.end()) { ++misses; return false; }
        ++hits;
        policy.onAccess(key);
        if (out) *out = it->second;
        return true;
    }

    bool remove(const Key& key) {
        auto it = data.find(key);
        if (it == data.end()) return false;
        data.erase(it);
        policy.onRemove(key);
        return true;
    }

    bool contains(const Key& key) const { return data.count(key) > 0; }
    int  size() const { return static_cast<int>(data.size()); }
};

#endif /* POLICY_TEST_HELPER_HPP */
