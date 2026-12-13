#include <iostream>
#include "cache/Cache.hpp"

int main() {
    Cache cache;
    cache.Create(2);
    // cache.SetModeAdaptive();

    int value;

    cache.Put("A", 10);
    cache.Put("B", 20);

    std::cout << "Initial policy: FIFO\n\n";

    cache.Get("A", value);
    cache.Get("B", value);
    cache.Get("A", value);
    cache.Get("C", value);
    cache.Get("A", value);

    std::cout << "After evaluation:\n";
    std::cout << "Switch count: "
              << cache.GetSwitchCount() << '\n';

    return 0;
}