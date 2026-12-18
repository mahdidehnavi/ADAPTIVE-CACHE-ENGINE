
#include "cache/Cache.hpp"
#include "TestUtil.hpp"

#include <stdexcept>
#include <vector>
#include <string>

void testCreate() {
    Cache cache;
    cache.Create(3);

    CHECK(cache.GetCapacity() == 3);
    CHECK(cache.GetSize() == 0);
    CHECK(cache.GetMode() == PolicyType::FIFO);
    CHECK(cache.GetActivePolicyName() == "FIFO");
}

void testPutAndGet() {
    Cache cache;
    cache.Create(3);

    cache.Put("A", 10);
    cache.Put("B", 20);

    int value = 0;

    CHECK(cache.Get("A", value));
    CHECK(value == 10);

    CHECK(cache.Get("B", value));
    CHECK(value == 20);

    CHECK(cache.GetSize() == 2);
    CHECK(cache.hits == 2);
    CHECK(cache.misses == 0);
}

void testGetMissingKey() {
    Cache cache;
    cache.Create(3);

    int value = 0;

    CHECK(!cache.Get("X", value));
    CHECK(cache.misses == 1);
    CHECK(cache.hits == 0);
}

void testUpdateExistingKey() {
    Cache cache;
    cache.Create(3);

    cache.Put("A", 10);
    cache.Put("B", 20);
    cache.Put("A", 100);

    int value = 0;

    CHECK(cache.Get("A", value));
    CHECK(value == 100);
    CHECK(cache.GetSize() == 2);
}

void testRemove() {
    Cache cache;
    cache.Create(3);

    cache.Put("A", 10);
    cache.Put("B", 20);

    CHECK(cache.Remove("A"));
    CHECK(cache.GetSize() == 1);

    int value = 0;
    CHECK(!cache.Get("A", value));
    CHECK(cache.Get("B", value));
    CHECK(value == 20);

    CHECK(!cache.Remove("X"));
}

void testFIFOEviction() {
    Cache cache;
    cache.Create(2);

    cache.Put("A", 10);
    cache.Put("B", 20);
    cache.Put("C", 30);

    int value = 0;

    CHECK(!cache.Get("A", value));
    CHECK(cache.Get("B", value));
    CHECK(value == 20);
    CHECK(cache.Get("C", value));
    CHECK(value == 30);

    CHECK(cache.GetSize() == 2);
    CHECK(cache.evictions == 1);
    CHECK(cache.lastEvicted == "A");
}

void testCapacityOne() {
    Cache cache;
    cache.Create(1);

    cache.Put("A", 10);
    cache.Put("B", 20);

    int value = 0;

    CHECK(!cache.Get("A", value));
    CHECK(cache.Get("B", value));
    CHECK(value == 20);
    CHECK(cache.evictions == 1);
}

void testInvalidCapacity() {
    Cache cache;

    bool exceptionThrown = false;

    try {
        cache.Create(0);
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    CHECK(exceptionThrown);
}

void testCreateResetsCache() {
    Cache cache;
    cache.Create(3);

    cache.Put("A", 10);
    cache.Put("B", 20);

    int value = 0;
    cache.Get("A", value);

    cache.Create(5);

    CHECK(cache.GetCapacity() == 5);
    CHECK(cache.GetSize() == 0);
    CHECK(cache.hits == 0);
    CHECK(cache.misses == 0);
    CHECK(cache.evictions == 0);
    CHECK(cache.GetSwitchCount() == 0);
}

void testAdaptiveSwitchToLFU() {
    Cache cache;
    cache.Create(2);
    cache.SetModeAdaptive();

    cache.Put("A", 10);
    cache.Put("B", 20);

    CHECK(cache.GetActivePolicyName() == "FIFO");

    int value = 0;

    std::vector<Key> requests = {
        "A", "A", "B", "C"
    };

    for (const Key& key : requests) {
        cache.Get(key, value);
    }

    for (int i = 0; i < 96; ++i) {
        cache.Get("A", value);
    }

    CHECK(cache.GetActivePolicyName() == "LFU");
    CHECK(cache.GetSwitchCount() == 1);

    CHECK(cache.GetSize() == 2);

    CHECK(cache.Get("A", value));
    CHECK(value == 10);

    CHECK(cache.Get("B", value));
    CHECK(value == 20);
}
int main() {
    testCreate();
    testPutAndGet();
    testGetMissingKey();
    testUpdateExistingKey();
    testRemove();
    testFIFOEviction();
    testCapacityOne();
    testInvalidCapacity();
    testCreateResetsCache();
    testAdaptiveSwitchToLFU();

    return testResult();
}
