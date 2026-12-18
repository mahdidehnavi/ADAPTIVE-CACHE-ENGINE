#pragma once

#include <string>
#include <vector>

#include "cache/CacheEntry.hpp"

enum PolicyType {FIFO, LRU ,ADAPTIVE, LFU};

class ReplacementPolicy {
public:
    virtual ~ReplacementPolicy() = default;

    virtual void onInsert(const Key& key) = 0;  // گره‌ی جدید جلوی لیست + ثبت توی ایندکس
    virtual void onAccess(const Key& key) = 0;  // گره استفاده شده رو در ال آر یو moveToFront می‌کنه
    virtual void onRemove(const Key& key) = 0;  // از index پیدا کن، از لیست و index حذف کن

    virtual bool contains(const Key& key) const = 0;
    
    virtual Key evict() = 0;    // قربانی بعدی را انتخاب، از ساختار حذف و کلیدش را برمی‌گرداند.

    virtual std::vector<Key> order() const = 0; // ترتیب کلیدها از «قربانی بعدی» تا «آخرین قربانی» (برای DISPLAY و ساخت سیاست جدید)

    virtual void        clear() = 0;
    virtual int         size() const = 0;
    virtual std::string name() const = 0;     // "FIFO" یا "LRU"
};
