#include <algorithm>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "TestUtil.hpp"
#include "PolicyTestHelper.hpp"
#include "policies/FIFOPolicy.hpp"

using Keys = std::vector<Key>;

// مثال خود پروژه: ظرفیت ۳، درج A,B,C، خواندن A، درج D  =>  A حذف می‌شود
static void testSpecExample() {
    FIFOPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    cache.put("C", 3);
    CHECK(cache.get("A"));                       // خواندن A
    cache.put("D", 4);

    CHECK(cache.lastEvicted == "A");             // با وجود خواندن، A قدیمی‌ترین ورودی است
    CHECK(!cache.contains("A"));
    CHECK((policy.order() == Keys{"B", "C", "D"}));
    CHECK(cache.evictions == 1);
    CHECK(policy.checkInvariants());
}

static void testGetDoesNotChangeOrder() {
    FIFOPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    cache.put("C", 3);
    cache.get("A");
    cache.get("A");
    cache.get("B");
    CHECK((policy.order() == Keys{"A", "B", "C"}));
}

static void testUpdateKeepsPosition() {
    FIFOPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    cache.put("C", 3);
    cache.put("A", 100);                         // به‌روزرسانی: A همچنان قدیمی‌ترین است
    CHECK(cache.size() == 3);                    // کلید تکراری ساخته نشد
    CHECK((policy.order() == Keys{"A", "B", "C"}));
    int v = 0;
    CHECK(cache.get("A", &v));
    CHECK(v == 100);

    cache.put("D", 4);
    CHECK(cache.lastEvicted == "A");             // پس A حذف می‌شود
}

static void testMissDoesNotChangeOrder() {
    FIFOPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    CHECK(!cache.get("Z"));
    CHECK(cache.misses == 1);
    CHECK((policy.order() == Keys{"A", "B"}));
}

static void testManualRemove() {
    FIFOPolicy policy;
    MiniCache cache(policy, 3);
    cache.put("A", 1);
    cache.put("B", 2);
    cache.put("C", 3);

    CHECK(cache.remove("B"));                    // حذف از وسط
    CHECK((policy.order() == Keys{"A", "C"}));
    CHECK(cache.size() == 2);
    CHECK(policy.checkInvariants());

    CHECK(!cache.remove("Z"));                   // کلید ناموجود: بدون تغییر
    CHECK((policy.order() == Keys{"A", "C"}));

    cache.put("D", 4);                           // جا بود، حذفی اتفاق نمی‌افتد
    CHECK(cache.evictions == 0);
    cache.put("E", 5);                           // حالا پر بود: قدیمی‌ترین یعنی A
    CHECK(cache.lastEvicted == "A");
    CHECK((policy.order() == Keys{"C", "D", "E"}));
}

static void testCapacityOne() {
    FIFOPolicy policy;
    MiniCache cache(policy, 1);
    cache.put("A", 1);
    cache.put("B", 2);
    CHECK(cache.lastEvicted == "A");
    CHECK((policy.order() == Keys{"B"}));
    cache.put("C", 3);
    CHECK(cache.lastEvicted == "B");
    CHECK((policy.order() == Keys{"C"}));
    CHECK(cache.evictions == 2);
}

static void testEvictOrderAndEmpty() {
    FIFOPolicy policy;
    for (const char* k : {"A", "B", "C", "D", "E"}) policy.onInsert(k);
    CHECK(policy.size() == 5);
    CHECK(policy.evict() == "A");
    CHECK(policy.evict() == "B");
    CHECK(policy.evict() == "C");
    CHECK(policy.evict() == "D");
    CHECK(policy.evict() == "E");
    CHECK(policy.size() == 0);

    bool threw = false;
    try {
        policy.evict();
    } catch (const std::out_of_range&) {
        threw = true;
    }
    CHECK(threw);                                // evict روی سیاست خالی خطا می‌دهد
}

static void testDuplicateInsertAndName() {
    FIFOPolicy policy;
    policy.onInsert("A");
    policy.onInsert("A");                        // تکراری: نادیده گرفته می‌شود
    CHECK(policy.size() == 1);
    CHECK(policy.name() == "FIFO");
}

static void testClear() {
    FIFOPolicy policy;
    policy.onInsert("A");
    policy.onInsert("B");
    policy.clear();
    CHECK(policy.size() == 0);
    CHECK(policy.order().empty());
    policy.onInsert("X");                        // بعد از clear قابل استفاده است
    CHECK((policy.order() == Keys{"X"}));
    CHECK(policy.checkInvariants());
}

// تست تصادفی: نتیجه‌ی FIFOPolicy را با یک مدل خیلی ساده (vector) مقایسه می‌کنیم.
static void testRandomAgainstReferenceModel() {
    const int capacity = 5;
    FIFOPolicy policy;
    MiniCache cache(policy, capacity);
    Keys model;                                  // قدیمی‌ترین در ابتدا

    std::mt19937 rng(12345);
    for (int step = 0; step < 5000; ++step) {
        Key key(1, static_cast<char>('A' + rng() % 9));
        int op = static_cast<int>(rng() % 3);
        auto pos = std::find(model.begin(), model.end(), key);

        if (op == 0) {                           // PUT
            if (pos == model.end()) {
                if (static_cast<int>(model.size()) == capacity) model.erase(model.begin());
                model.push_back(key);
            }
            cache.put(key, step);
        } else if (op == 1) {                    // GET (ترتیب تغییر نمی‌کند)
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
    testGetDoesNotChangeOrder();
    testUpdateKeepsPosition();
    testMissDoesNotChangeOrder();
    testManualRemove();
    testCapacityOne();
    testEvictOrderAndEmpty();
    testDuplicateInsertAndName();
    testClear();
    testRandomAgainstReferenceModel();
    return testResult();
}