#include "workload/WorkloadGenerator.hpp"

#include <random>
#include <stdexcept>
#include <string>
#include <vector>

    namespace {

    Key makeAlphabeticKey(int index) {
        if (index < 0) {
            throw std::invalid_argument("Key index cannot be negative");
        }
        if (index < 26) {
            return Key(1, static_cast<char>('A' + index));
        }
        return "K" + std::to_string(index);
    }

    Key makeFirstChangingHotKey(int index) {
        if (index < 22) {
            return Key(1, static_cast<char>('A' + index));
        }
        return "OLD_" + std::to_string(index);
    }

    Key makeSecondHotKey(int index) {
        static const char keys[] = {'W', 'X', 'Y', 'Z'};
        if (index < 4) {
            return Key(1, keys[index]);
        }
        return "NEW_" + std::to_string(index);
    }

    Value valueForKey(const Key& key) {
        // مقدار ثابت و قابل تکرار برای شبیه‌سازی منبع اصلی داده‌ها.
        unsigned int value = 0;
        for (unsigned char ch : key) {
            value = value * 31U + ch;
        }
        return static_cast<Value>(value & 0x7fffffffU);
    }

    void appendRandomGets(
        Workload& workload,
        const std::vector<Key>& keys,
        int count,
        std::mt19937& generator
    ) {
        std::uniform_int_distribution<std::size_t> distribution(0, keys.size() - 1);
        for (int i = 0; i < count; ++i) {
            const Key& key = keys[distribution(generator)];
            workload.addGet(key, valueForKey(key));
        }
    }

    } // namespace

    Workload WorkloadGenerator::GenerateRepeatedHotSet(
        int hotSetSize,
        int requestCount,
        unsigned int seed
    ) {
        if (hotSetSize <= 0 || requestCount <= 0) {
            throw std::invalid_argument("Hot set size and request count must be positive");
        }

        Workload workload("Repeated Hot Set");
        std::vector<Key> keys;
        keys.reserve(static_cast<std::size_t>(hotSetSize));

        for (int i = 0; i < hotSetSize; ++i) {
            keys.push_back(makeAlphabeticKey(i));
        }

        std::mt19937 generator(seed);
        appendRandomGets(workload, keys, requestCount, generator);
        return workload;
    }

    Workload WorkloadGenerator::GenerateSequentialScan(
        int cacheCapacity,
        int scanLength,
        int initialHotSetSize
    ) {
        if (cacheCapacity <= 0) {
            throw std::invalid_argument("Cache capacity must be positive");
        }
        if (initialHotSetSize == -1) {
            initialHotSetSize = cacheCapacity;
        }
        if (initialHotSetSize <= 0 || initialHotSetSize > cacheCapacity) {
            throw std::invalid_argument("Initial hot set must be between 1 and cache capacity");
        }
        if (scanLength <= cacheCapacity) {
            throw std::invalid_argument("Sequential scan length must exceed cache capacity");
        }

        Workload workload("Sequential Scan");
        std::vector<Key> initialKeys;
        initialKeys.reserve(static_cast<std::size_t>(initialHotSetSize));

        // مرحله اول: قراردادن داده‌های پرتکرار اولیه در Cache.
        for (int i = 0; i < initialHotSetSize; ++i) {
            Key key = "HOT_" + std::to_string(i);
            initialKeys.push_back(key);
            workload.addPut(key, valueForKey(key));
        }

        // مرحله دوم: پیمایش داده‌های جدید و متمایز.
        for (int i = 0; i < scanLength; ++i) {
            Key key = "SCAN_" + std::to_string(i);
            workload.addGet(key, valueForKey(key));
        }

        // مرحله سوم: بررسی اینکه چه تعداد از داده‌های اولیه باقی مانده‌اند.
        for (const Key& key : initialKeys) {
            workload.addGet(key, valueForKey(key));
        }

        return workload;
    }

    Workload WorkloadGenerator::GenerateChangingHotSet(
        int hotSetSize,
        int requestsPerPhase,
        unsigned int seed
    ) {
        if (hotSetSize <= 0 || requestsPerPhase <= 0) {
            throw std::invalid_argument("Hot set size and requests per phase must be positive");
        }

        Workload workload("Changing Hot Set");
        std::vector<Key> firstSet;
        std::vector<Key> secondSet;
        firstSet.reserve(static_cast<std::size_t>(hotSetSize));
        secondSet.reserve(static_cast<std::size_t>(hotSetSize));

        for (int i = 0; i < hotSetSize; ++i) {
            firstSet.push_back(makeFirstChangingHotKey(i));
            secondSet.push_back(makeSecondHotKey(i));
        }

        std::mt19937 generator(seed);

        appendRandomGets(workload, firstSet, requestsPerPhase, generator);

        appendRandomGets(workload, secondSet, requestsPerPhase, generator);

        return workload;
    }