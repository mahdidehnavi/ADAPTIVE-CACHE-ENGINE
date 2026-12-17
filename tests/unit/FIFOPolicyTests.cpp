
#include <algorithm>
#include <random>
#include <string>
#include <vector>

#include "TestUtil.hpp"
#include "cache/Cache.hpp"

using Keys = std::vector<Key>;

static Keys getOrder(const Cache& cache) {
    Keys result;

    for (const auto& entry : cache.GetEntries()) {
        result.push_back(entry.first);
    }

    return result;
}

static bool contains(const Cache& cache, const Key& key) {
    for (const auto& entry : cache.GetEntries()) {
        if (entry.first == key) {
            return true;
        }
    }

    return false;
}

static void testSpecExample() {
    Cache cache;
    cache.Create(3);
    cache.SetModeFIFO();

    cache.Put("A", 1);
    cache.Put("B", 2);
    cache.Put("C", 3);

    int value = 0;
    CHECK(cache.Get("A", value));

    cache.Put("D", 4);

    CHECK(cache.lastEvicted == "A");
    CHECK(!contains(cache, "A"));
    CHECK((getOrder(cache) == Keys{"B", "C", "D"}));
    CHECK(cache.evictions == 1);
    CHECK(cache.GetSize() == 3);
}

static void testGetDoesNotChangeOrder() {
    Cache cache;
    cache.Create(3);
    cache.SetModeFIFO();

    cache.Put("A", 1);
    cache.Put("B", 2);
    cache.Put("C", 3);

    int value = 0;
    cache.Get("A", value);
    cache.Get("A", value);
    cache.Get("B", value);

    CHECK((getOrder(cache) == Keys{"A", "B", "C"}));
}

static void testUpdateKeepsPosition() {
    Cache cache;
    cache.Create(3);
    cache.SetModeFIFO();

    cache.Put("A", 1);
    cache.Put("B", 2);
    cache.Put("C", 3);
    cache.Put("A", 100);

    CHECK(cache.GetSize() == 3);
    CHECK((getOrder(cache) == Keys{"A", "B", "C"}));

    int value = 0;
    CHECK(cache.Get("A", value));
    CHECK(value == 100);

    cache.Put("D", 4);
    CHECK(cache.lastEvicted == "A");
}

static void testMissDoesNotChangeOrder() {
    Cache cache;
    cache.Create(3);
    cache.SetModeFIFO();

    cache.Put("A", 1);
    cache.Put("B", 2);

    int value = 0;
    CHECK(!cache.Get("Z", value));
    CHECK(cache.misses == 1);
    CHECK((getOrder(cache) == Keys{"A", "B"}));
}

static void testManualRemove() {
    Cache cache;
    cache.Create(3);
    cache.SetModeFIFO();

    cache.Put("A", 1);
    cache.Put("B", 2);
    cache.Put("C", 3);

    CHECK(cache.Remove("B"));
    CHECK((getOrder(cache) == Keys{"A", "C"}));
    CHECK(cache.GetSize() == 2);

    CHECK(!cache.Remove("Z"));
    CHECK((getOrder(cache) == Keys{"A", "C"}));

    cache.Put("D", 4);
    CHECK(cache.evictions == 0);

    cache.Put("E", 5);
    CHECK(cache.lastEvicted == "A");
    CHECK((getOrder(cache) == Keys{"C", "D", "E"}));
}

static void testCapacityOne() {
    Cache cache;
    cache.Create(1);
    cache.SetModeFIFO();

    cache.Put("A", 1);
    cache.Put("B", 2);

    CHECK(cache.lastEvicted == "A");
    CHECK((getOrder(cache) == Keys{"B"}));

    cache.Put("C", 3);

    CHECK(cache.lastEvicted == "B");
    CHECK((getOrder(cache) == Keys{"C"}));
    CHECK(cache.evictions == 2);
}

static void testEvictionOrder() {
    Cache cache;
    cache.Create(5);
    cache.SetModeFIFO();

    for (const char* key : {"A", "B", "C", "D", "E"}) {
        cache.Put(key, 1);
    }

    cache.Put("F", 1);
    CHECK(cache.lastEvicted == "A");

    cache.Put("G", 1);
    CHECK(cache.lastEvicted == "B");
}

static void testDuplicateInsert() {
    Cache cache;
    cache.Create(3);
    cache.SetModeFIFO();

    cache.Put("A", 1);
    cache.Put("A", 2);

    CHECK(cache.GetSize() == 1);

    int value = 0;
    CHECK(cache.Get("A", value));
    CHECK(value == 2);
}

static void testClear() {
    Cache cache;
    cache.Create(3);
    cache.SetModeFIFO();

    cache.Put("A", 1);
    cache.Put("B", 2);
    cache.clear();

    CHECK(cache.GetSize() == 0);
    CHECK(cache.GetEntries().empty());

    cache.Put("X", 10);
    CHECK((getOrder(cache) == Keys{"X"}));
}

static void testRandomAgainstReferenceModel() {
    const int capacity = 5;

    Cache cache;
    cache.Create(capacity);
    cache.SetModeFIFO();

    Keys model;
    std::mt19937 rng(12345);

    for (int step = 0; step < 5000; ++step) {
        Key key(1, static_cast<char>('A' + rng() % 9));
        int op = static_cast<int>(rng() % 3);

        auto pos = std::find(model.begin(), model.end(), key);

        if (op == 0) {
            if (pos == model.end()) {
                if (static_cast<int>(model.size()) == capacity) {
                    model.erase(model.begin());
                }
                model.push_back(key);
            }

            cache.Put(key, step);
        }
        else if (op == 1) {
            int value = 0;
            cache.Get(key, value);
        }
        else {
            if (pos != model.end()) {
                model.erase(pos);
            }

            cache.Remove(key);
        }

        CHECK(getOrder(cache) == model);
        CHECK(cache.GetSize() <= capacity);
    }
}

int main() {
    testSpecExample();
    testGetDoesNotChangeOrder();
    testUpdateKeepsPosition();
    testMissDoesNotChangeOrder();
    testManualRemove();
    testCapacityOne();
    testEvictionOrder();
    testDuplicateInsert();
    testClear();
    testRandomAgainstReferenceModel();

    return testResult();
}
