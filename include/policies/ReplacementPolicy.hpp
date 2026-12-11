#ifndef REPLACEMENT_POLICY_HPP
#define REPLACEMENT_POLICY_HPP

#include <string>
#include <vector>
#include "cache/CacheEntry.hpp"

// اینترفیس مشترک سیاست‌های جایگزینی (FIFO، LRU و ...).
//
// سیاست فقط «ترتیب کلیدها» را نگه می‌دارد.
// مقدار داده‌ها، ظرفیت و آمار (Hit/Miss/Eviction) کار Cache است.
// پس سیاست مستقل از Cache ساخته می‌شود و Shadow Cacheها هم می‌توانند ازش استفاده کنند.
class ReplacementPolicy {
public:
    virtual ~ReplacementPolicy() = default;   // حتماً virtual

    virtual void onInsert(const Key& key) = 0;  // کلید جدید وارد کش شد
    virtual void onAccess(const Key& key) = 0;  // GET موفق یا PUT روی کلید موجود
    virtual void onRemove(const Key& key) = 0;  // REMOVE دستی

    // قربانی بعدی را انتخاب، از ساختار حذف و کلیدش را برمی‌گرداند.
    // پیش‌شرط: سیاست خالی نباشد.
    virtual Key evict() = 0;

    // ترتیب کلیدها از «قربانی بعدی» تا «آخرین قربانی» (برای DISPLAY و ساخت سیاست جدید)
    virtual std::vector<Key> order() const = 0;

    virtual void clear() = 0;
    virtual int  size() const = 0;
    virtual std::string name() const = 0;     // "FIFO" یا "LRU"
};

#endif /* REPLACEMENT_POLICY_HPP */