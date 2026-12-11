#ifndef FIFO_POLICY_HPP
#define FIFO_POLICY_HPP

#include <string>
#include <unordered_map>
#include <vector>

#include "cache/CacheEntry.hpp"
#include "data_structures/DoublyLinkedList.hpp"
#include "policies/ReplacementPolicy.hpp"

// FIFO: اولین کلیدی که وارد شده، اول حذف می‌شود.
// خواندن (GET) یا به‌روزرسانی (PUT روی کلید موجود) ترتیب را تغییر نمی‌دهد.
//
// ساختار:
//   list  : ترتیب ورود (جلو = تازه‌ترین ورودی، عقب = قدیمی‌ترین ورودی)
//   index : کلید -> گره‌ی همان کلید در لیست (برای رسیدن به گره در O(1))
class FIFOPolicy : public ReplacementPolicy {
    DoublyLinkedList               list;
    std::unordered_map<Key, Node*> index;

public:
    void onInsert(const Key& key) override;
    void onAccess(const Key& key) override;   // در FIFO کاری نمی‌کند
    void onRemove(const Key& key) override;
    Key  evict() override;                    // std::out_of_range اگر خالی باشد

    std::vector<Key> order() const override;
    void clear() override;
    int size() const override;
    std::string name() const override;

    // برای تست: آیا لیست و index با هم هماهنگ‌اند؟
    bool checkInvariants() const;
};

#endif /* FIFO_POLICY_HPP */