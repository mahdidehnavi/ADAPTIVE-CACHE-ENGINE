#include <algorithm>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "TestUtil.hpp"
#include "PolicyTestHelper.hpp"
#include "policies/LRUPolicy.hpp"

using Keys = std::vector<Key>;

// مثال خود پروژه: ظرفیت ۳، درج A,B,C، خواندن A، درج D  =>  B حذف می‌شود
static void testSpecExample() {
    LRUPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    cache.put("C", 3);
    CHECK(cache.get("A"));                       // A تازه‌ترین استفاده می‌شود
    cache.put("D", 4);

    CHECK(cache.lastEvicted == "B");             // B بیشترین مدت بی‌استفاده بوده
    CHECK(!cache.contains("B"));
    // ترتیب: کم‌استفاده‌ترین -> پراستفاده‌ترین (مثل خروجی نمونه‌ی PDF: C=3, A=1, D=4)
    CHECK((policy.order() == Keys{"C", "A", "D"}));
    CHECK(cache.evictions == 1);
    CHECK(policy.checkInvariants());
}

static void testGetMovesToMostRecent() {
    LRUPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    cache.put("C", 3);
    cache.get("A");
    CHECK((policy.order() == Keys{"B", "C", "A"}));
    cache.get("B");
    CHECK((policy.order() == Keys{"C", "A", "B"}));
    cache.get("B");                              // تکرار روی تازه‌ترین: ترتیب ثابت
    CHECK((policy.order() == Keys{"C", "A", "B"}));
}

static void testMissDoesNotChangeOrder() {
    LRUPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    cache.put("C", 3);
    CHECK(!cache.get("Z"));                      // GET ناموفق
    CHECK(cache.misses == 1);
    CHECK((policy.order() == Keys{"A", "B", "C"}));
}

static void testUpdateMovesToMostRecent() {
    LRUPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    cache.put("C", 3);
    cache.put("A", 100);                         // PUT روی کلید موجود: مقدار عوض و A تازه‌ترین
    CHECK(cache.size() == 3);                    // کلید تکراری ساخته نشد
    CHECK((policy.order() == Keys{"B", "C", "A"}));
    int v = 0;
    CHECK(cache.get("A", &v));
    CHECK(v == 100);

    cache.put("D", 4);
    CHECK(cache.lastEvicted == "B");
}

static void testManualRemove() {
    LRUPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    cache.put("C", 3);

    CHECK(cache.remove("B"));                    // حذف از وسط
    CHECK((policy.order() == Keys{"A", "C"}));
    CHECK(policy.checkInvariants());

    CHECK(!cache.remove("Z"));                   // ناموجود: بدون تغییر
    CHECK((policy.order() == Keys{"A", "C"}));

    cache.put("D", 4);                           // جا بود
    CHECK(cache.evictions == 0);
    cache.get("A");                              // A تازه‌ترین؛ حالا C کم‌استفاده‌ترین است
    cache.put("E", 5);
    CHECK(cache.lastEvicted == "C");
    CHECK((policy.order() == Keys{"D", "A", "E"}));
}

static void testCapacityOne() {
    LRUPolicy policy;
    MiniCache cache(policy, 1);
    cache.put("A", 1);
    cache.put("B", 2);
    CHECK(cache.lastEvicted == "A");
    CHECK((policy.order() == Keys{"B"}));
    cache.get("B");
    cache.put("C", 3);
    CHECK(cache.lastEvicted == "B");
    CHECK((policy.order() == Keys{"C"}));
}

static void testEvictOrderAndEmpty() {
    LRUPolicy policy;
    for (const char* k : {"A", "B", "C"}) policy.onInsert(k);
    policy.onAccess("A");                        // ترتیب: B C A
    CHECK(policy.evict() == "B");
    CHECK(policy.evict() == "C");
    CHECK(policy.evict() == "A");
    CHECK(policy.size() == 0);

    bool threw = false;
    try {
        policy.evict();
    } catch (const std::out_of_range&) {
        threw = true;
    }
    CHECK(threw);
}

static void testOnAccessUnknownKeyIsIgnored() {
    LRUPolicy policy;
    policy.onInsert("A");
    policy.onAccess("Z");                        // کلیدی که وجود ندارد
    policy.onRemove("Z");
    CHECK(policy.size() == 1);
    CHECK((policy.order() == Keys{"A"}));
    CHECK(policy.name() == "LRU");
}

static void testClear() {
    LRUPolicy policy;
    policy.onInsert("A");
    policy.onInsert("B");
    policy.clear();
    CHECK(policy.size() == 0);
    CHECK(policy.order().empty());
    policy.onInsert("X");
    CHECK((policy.order() == Keys{"X"}));
    CHECK(policy.checkInvariants());
}

// تست تصادفی: نتیجه‌ی LRUPolicy را با یک مدل خیلی ساده (vector) مقایسه می‌کنیم.
static void testRandomAgainstReferenceModel() {
    const int capacity = 5;
    LRUPolicy policy;
    MiniCache cache(policy, capacity);
    Keys model;                                  // کم‌استفاده‌ترین در ابتدا

    std::mt19937 rng(54321);
    for (int step = 0; step < 5000; ++step) {
        Key key(1, static_cast<char>('A' + rng() % 9));
        int op = static_cast<int>(rng() % 3);
        auto pos = std::find(model.begin(), model.end(), key);

        if (op == 0) {                           // PUT
            if (pos != model.end()) {
                model.erase(pos);                // موجود: به تازه‌ترین می‌رود
            } else if (static_cast<int>(model.size()) == capacity) {
                model.erase(model.begin());      // پر است: کم‌استفاده‌ترین حذف می‌شود
            }
            model.push_back(key);
            cache.put(key, step);
        } else if (op == 1) {                    // GET
            if (pos != model.end()) {
                model.erase(pos);
                model.push_back(key);
            }
            cache.get(key);
        } else {                                 // REMOVE
            if (pos != model.end()) model.erase(pos);
            cache.remove(key);
        }
        CHECK(policy.order() == model);
        CHECK(policy.checkInvariants());
        CHECK(cache.size() <= capacity);
    }
}

int main() {
    testSpecExample();
    testGetMovesToMostRecent();
    testMissDoesNotChangeOrder();
    testUpdateMovesToMostRecent();
    testManualRemove();
    testCapacityOne();
    testEvictOrderAndEmpty();
    testOnAccessUnknownKeyIsIgnored();
    testClear();
    testRandomAgainstReferenceModel();
    return testResult();
}