
#include "cache/Cache.hpp"
#include "TestUtil.hpp"

#include <vector>
#include <string>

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

// Example: A has higher frequency, B must be evicted.
static void testSpecExample() {
    Cache cache;
    cache.Create(3);
    cache.SetModeLFU();

    cache.Put("A", 1);
    cache.Put("B", 2);
    cache.Put("C", 3);

    int value = 0;
    cache.Get("A", value);

    cache.Put("D", 4);

    CHECK(cache.lastEvicted == "B");
    CHECK(!contains(cache, "B"));
    CHECK(contains(cache, "A"));
    CHECK(contains(cache, "C"));
    CHECK(contains(cache, "D"));
    CHECK(cache.GetSize() == 3);
}

// GET increases frequency; PUT update must not.
static void testFrequencyUpdate() {
    Cache cache;
    cache.Create(2);
    cache.SetModeLFU();

    cache.Put("A", 1);
    cache.Put("B", 2);

    int value = 0;

    cache.Get("A", value);
    cache.Put("B", 20);

    cache.Put("C", 3);

    CHECK(cache.lastEvicted == "B");
    CHECK(!contains(cache, "B"));
    CHECK(contains(cache, "A"));
}

// Equal frequency: least recently used entry is evicted.
static void testLRUTieBreak() {
    Cache cache;
    cache.Create(3);
    cache.SetModeLFU();

    cache.Put("A", 1);
    cache.Put("B", 2);
    cache.Put("C", 3);

    int value = 0;
    cache.Get("A", value);

    cache.Put("D", 4);

    CHECK(cache.lastEvicted == "B");
    CHECK((getOrder(cache) == Keys{"C", "D", "A"}));
}

// GET miss must not insert or increase any frequency.
static void testMissDoesNotChangeCache() {
    Cache cache;
    cache.Create(2);
    cache.SetModeLFU();

    cache.Put("A", 1);
    cache.Put("B", 2);

    int value = 0;
    CHECK(!cache.Get("X", value));

    CHECK(cache.GetSize() == 2);
    CHECK(contains(cache, "A"));
    CHECK(contains(cache, "B"));
}

// REMOVE must remove the entry from LFU structures.
static void testRemove() {
    Cache cache;
    cache.Create(3);
    cache.SetModeLFU();

    cache.Put("A", 1);
    cache.Put("B", 2);
    cache.Put("C", 3);

    CHECK(cache.Remove("B"));
    CHECK(!contains(cache, "B"));

    cache.Put("D", 4);

    CHECK(cache.GetSize() == 3);
    CHECK(contains(cache, "A"));
    CHECK(contains(cache, "C"));
    CHECK(contains(cache, "D"));
}

// Capacity one.
static void testCapacityOne() {
    Cache cache;
    cache.Create(1);
    cache.SetModeLFU();

    cache.Put("A", 1);
    cache.Put("B", 2);

    CHECK(cache.lastEvicted == "A");
    CHECK((getOrder(cache) == Keys{"B"}));
}

int main() {
    testSpecExample();
    testFrequencyUpdate();
    testLRUTieBreak();
    testMissDoesNotChangeCache();
    testRemove();
    testCapacityOne();

    return testResult();
}
