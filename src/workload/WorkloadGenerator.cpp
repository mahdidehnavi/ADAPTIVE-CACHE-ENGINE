#include "workload/WorkloadGenerator.hpp"

#include <stdexcept>
#include <string>
#include <random>
#include <vector>

namespace {

// تولید مقدار ثابت برای هر کلید
Value valueForKey(const Key& key) {
    unsigned int hash = 0;

    for (unsigned char ch : key) {
        hash = hash * 31U + ch;
    }

    return static_cast<Value>(hash & 0x7fffffffU);
}

// ساخت کلیدهای پیمایش متوالی
Key makeScanKey(int index) {
    if (index < 0) {
        throw std::invalid_argument("Scan index cannot be negative");
    }

    if (index < 26) {
        return Key(1, static_cast<char>('A' + index));
    }

    return "SCAN_" + std::to_string(index);
}

// اضافه کردن یک دنباله از درخواست‌های GET
void appendGetSequence(
    Workload& workload,
    const std::string& sequence,
    int requestCount
) {
    if (sequence.empty()) {
        throw std::invalid_argument("GET sequence cannot be empty");
    }

    if (requestCount < 0) {
        throw std::invalid_argument("Request count cannot be negative");
    }

    for (int i = 0; i < requestCount; ++i) {

        const Key key(
            1,
            sequence[static_cast<std::size_t>(i) % sequence.size()]
        );

        workload.addGet(key, valueForKey(key));
    }
}

} // namespace


// ==========================================
// Scenario 1: Repeated Hot Set
// ==========================================

Workload WorkloadGenerator::GenerateRepeatedHotSet(
    int hotSetSize,
    int requestCount,
    unsigned int seed
) {
    (void)seed;

    if (hotSetSize != 4) {
        throw std::invalid_argument(
            "Repeated Hot Set requires four keys: A, B, C, D"
        );
    }

    if (requestCount <= 0) {
        throw std::invalid_argument(
            "Request count must be positive"
        );
    }

    Workload workload("Repeated Hot Set");

    // الگوی نمونه PDF
    appendGetSequence(
        workload,
        "ABCABDABCABD",
        requestCount
    );

    return workload;
}


// ==========================================
// Scenario 2: Sequential Scan
// ==========================================

Workload WorkloadGenerator::GenerateSequentialScan(
    int cacheCapacity,
    int scanLength,
    int initialHotSetSize
) {
    if (cacheCapacity <= 0) {
        throw std::invalid_argument(
            "Cache capacity must be positive"
        );
    }

    if (initialHotSetSize == -1) {
        initialHotSetSize = cacheCapacity;
    }

    if (initialHotSetSize <= 0 ||
        initialHotSetSize > cacheCapacity) {

        throw std::invalid_argument(
            "Initial hot set must be between 1 and cache capacity"
        );
    }

    if (scanLength <= cacheCapacity) {
        throw std::invalid_argument(
            "Sequential scan length must exceed cache capacity"
        );
    }

    Workload workload("Sequential Scan");

    // مرحله اول: قراردادن داده‌های اولیه در Cache

    for (int i = 0; i < initialHotSetSize; ++i) {

        const Key key = "HOT_" + std::to_string(i);

        workload.addPut(
            key,
            valueForKey(key)
        );
    }

    // مرحله دوم: درخواست داده‌های متوالی و جدید

    for (int i = 0; i < scanLength; ++i) {

        const Key key = makeScanKey(i);

        workload.addGet(
            key,
            valueForKey(key)
        );
    }

    // مرحله سوم: بررسی مجدد داده‌های اولیه

    for (int i = 0; i < initialHotSetSize; ++i) {

        const Key key = "HOT_" + std::to_string(i);

        workload.addGet(
            key,
            valueForKey(key)
        );
    }

    return workload;
}


// ==========================================
// Scenario 3: Changing Hot Set
// ==========================================

Workload WorkloadGenerator::GenerateChangingHotSet(
    int hotSetSize,
    int requestsPerPhase,
    unsigned int seed
) {
    (void)seed;

    if (hotSetSize != 4) {
        throw std::invalid_argument(
            "Changing Hot Set requires four keys per set"
        );
    }

    if (requestsPerPhase <= 0) {
        throw std::invalid_argument(
            "Requests per phase must be positive"
        );
    }

    Workload workload("Changing Hot Set");

    // مرحله اول: ABCDABCDAB
    appendGetSequence(
        workload,
        "ABCD",
        requestsPerPhase
    );

    // مرحله دوم: WXYZWXYZWX
    appendGetSequence(
        workload,
        "WXYZ",
        requestsPerPhase
    );

    // بررسی نهایی مجموعه جدید
    appendGetSequence(
        workload,
        "WXYZ",
        4
    );

    return workload;
}


Workload WorkloadGenerator::GenerateRandom(
    int requestCount,
    int keyCount,
    unsigned int seed
) {
    if (requestCount <= 0) {
        throw std::invalid_argument(
            "Request count must be positive"
        );
    }

    if (keyCount <= 0) {
        throw std::invalid_argument(
            "Key count must be positive"
        );
    }

    Workload workload("Random Workload");

    std::mt19937 generator(seed);

    std::uniform_int_distribution<int> keyDistribution(
        0, keyCount - 1
    );

    std::uniform_int_distribution<int> operationDistribution(
        0, 2
    );

    std::uniform_int_distribution<int> valueDistribution(
        1, 1000
    );

    for (int i = 0; i < requestCount; ++i) {

        int keyIndex = keyDistribution(generator);

        Key key = "K" + std::to_string(keyIndex);

        int operation = operationDistribution(generator);

        switch (operation) {

            case 0:
                workload.addGet(key, valueForKey(key));
                break;

            case 1:
                workload.addPut(
                    key,
                    valueDistribution(generator)
                );
                break;

            case 2:
                workload.addRemove(key);
                break;
        }
    }

    return workload;
}