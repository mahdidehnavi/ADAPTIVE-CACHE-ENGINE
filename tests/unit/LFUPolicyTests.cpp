#include "policies/LFUPolicy.hpp"
#include "TestUtil.hpp"

int main() {
    LFUPolicy lfu;

    // Insert
    lfu.onInsert("A");
    lfu.onInsert("B");
    lfu.onInsert("C");

    CHECK(lfu.size() == 3);
    CHECK(lfu.contains("A"));
    CHECK(lfu.checkInvariants());

    // Access
    lfu.onAccess("A");
    lfu.onAccess("A");
    lfu.onAccess("B");

    CHECK(lfu.checkInvariants());

    // Expected order:
    // C (frequency 1)
    // B (frequency 2)
    // A (frequency 3)

    auto order = lfu.order();

    CHECK(order.size() == 3);
    CHECK(order[0] == "C");
    CHECK(order[1] == "B");
    CHECK(order[2] == "A");

    // Eviction
    CHECK(lfu.evict() == "C");
    CHECK(!lfu.contains("C"));
    CHECK(lfu.size() == 2);
    CHECK(lfu.checkInvariants());

    return 0;
}