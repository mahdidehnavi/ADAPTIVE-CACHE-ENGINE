#ifndef LRU_POLICY_HPP
#define LRU_POLICY_HPP

#include <string>
#include <unordered_map>
#include <vector>

#include "cache/CacheEntry.hpp"
#include "data_structures/DoublyLinkedList.hpp"
#include "policies/ReplacementPolicy.hpp"

// LRU: کلیدی که بیشترین مدت است استفاده نشده، اول حذف می‌شود.
// هر دسترسی موفق (GET) یا PUT روی کلید موجود، کلید را به «تازه‌ترین» می‌برد.
//
// ساختار:
//   list  : ترتیب استفاده (جلو = MRU یعنی تازه‌ترین استفاده، عقب = LRU یعنی قدیمی‌ترین استفاده)
//   index : کلید -> گره‌ی همان کلید در لیست
class LRUPolicy : public ReplacementPolicy {
    DoublyLinkedList               list;
    std::unordered_map<Key, Node*> index;

public:
    void onInsert(const Key& key) override;
    void onAccess(const Key& key) override;   // گره را به جلو می‌برد
    void onRemove(const Key& key) override;
    Key  evict() override;                    // std::out_of_range اگر خالی باشد

    std::vector<Key> order() const override;
    void        clear() override;
    int         size() const override;
    std::string name() const override;

    // برای تست: آیا لیست و index با هم هماهنگ‌اند؟
    bool checkInvariants() const;
};

#endif /* LRU_POLICY_HPP */