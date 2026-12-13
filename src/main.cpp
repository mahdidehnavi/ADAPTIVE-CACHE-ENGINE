#include <iostream>
#include "cache/Cache.hpp"

using namespace std;

int main() {
    Cache cache;

    cache.Create(3);
    cache.SetModeLRU();

    cache.Put("A", 10);
    cache.Put("B", 20);
    cache.Put("C", 30);

    int value;

    // Access A: A becomes MRU
    cache.Get("A", value);

    // Insert D: B should be evicted
    cache.Put("D", 40);

    cout << "Get A: " << cache.Get("A", value) << endl;
    cout << "Get B: " << cache.Get("B", value) << endl;
    cout << "Get C: " << cache.Get("C", value) << endl;
    cout << "Get D: " << cache.Get("D", value) << endl;

    cout << "Hits: " << cache.hits << endl;
    cout << "Misses: " << cache.misses << endl;
    cout << "Evictions: " << cache.evictions << endl;
}