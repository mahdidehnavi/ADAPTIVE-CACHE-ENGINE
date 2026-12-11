#ifndef CACHE_ENTRY_HPP
#define CACHE_ENTRY_HPP

#include <string>

// انواع پایه‌ی مشترک کل پروژه.
// اگر روزی نوع کلید یا مقدار عوض شد، فقط همین‌جا باید تغییر کند.
using Key   = std::string;
using Value = int;

// یک جفت کلید-مقدار (مثلاً برای DISPLAY)
struct CacheEntry {
    Key   key;
    Value value;
};

#endif /* CACHE_ENTRY_HPP */