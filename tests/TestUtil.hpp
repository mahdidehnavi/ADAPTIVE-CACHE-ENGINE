#ifndef TEST_UTIL_HPP
#define TEST_UTIL_HPP

// یک ابزار تست خیلی ساده (بدون وابستگی به کتابخانه‌ی بیرونی).
// هر CHECK که شکست بخورد، پیام می‌دهد و در پایان برنامه کد خروج غیرصفر برمی‌گردد.

#include <iostream>

inline int& testFailures() {
    static int failures = 0;
    return failures;
}

#define CHECK(cond)                                                            \
    do {                                                                       \
        if (!(cond)) {                                                         \
            std::cerr << "FAILED: " << #cond << "  (" << __FILE__ << ":"       \
                      << __LINE__ << ")\n";                                    \
            ++testFailures();                                                  \
        }                                                                      \
    } while (0)

inline int testResult() {
    if (testFailures() == 0) {
        std::cout << "All tests passed.\n";
        return 0;
    }
    std::cerr << testFailures() << " check(s) failed.\n";
    return 1;
}

#endif /* TEST_UTIL_HPP */