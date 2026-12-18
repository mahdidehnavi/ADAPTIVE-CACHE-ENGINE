
#include "adaptive/AdaptiveController.hpp"
#include "adaptive/AdaptiveRequestWindow.hpp"
#include "TestUtil.hpp"

#include <vector>
#include <string>
#include <stdexcept>

// RollingRequestWindow tests

void testWindowAdd() {
    RollingRequestWindow window;
    window.SetWindow(3);

    window.add("A");
    window.add("B");

    CHECK(window.size() == 2);
    CHECK(!window.isFull());

    std::vector<Key> requests = window.getRequests();

    CHECK(requests.size() == 2);
    CHECK(requests[0] == "A");
    CHECK(requests[1] == "B");
}

void testWindowFull() {
    RollingRequestWindow window;
    window.SetWindow(3);

    window.add("A");
    window.add("B");
    window.add("C");

    CHECK(window.isFull());
    CHECK(window.size() == 3);
}

void testWindowCircularBehavior() {
    RollingRequestWindow window;
    window.SetWindow(3);

    window.add("A");
    window.add("B");
    window.add("C");
    window.add("D");

    std::vector<Key> requests = window.getRequests();

    CHECK(requests.size() == 3);
    CHECK(requests[0] == "B");
    CHECK(requests[1] == "C");
    CHECK(requests[2] == "D");
}

void testWindowClear() {
    RollingRequestWindow window;
    window.SetWindow(3);

    window.add("A");
    window.add("B");
    window.clear();

    CHECK(window.size() == 0);
    CHECK(!window.isFull());
    CHECK(window.getRequests().empty());
}

void testInvalidWindowSize() {
    RollingRequestWindow window;

    bool exceptionThrown = false;

    try {
        window.SetWindow(0);
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    CHECK(exceptionThrown);
}

// AdaptiveController tests

void testEvaluationTiming() {
    AdaptiveController controller;
    controller.CreatShadowCache(3);

    for (int i = 0; i < 99; ++i) {
        controller.recordGet("A");
        CHECK(!controller.shouldEvaluate());
    }

    controller.recordGet("A");
    CHECK(controller.shouldEvaluate());

    controller.evaluate(PolicyType::FIFO);

    for (int i = 0; i < 24; ++i) {
        controller.recordGet("A");
        CHECK(!controller.shouldEvaluate());
    }

    controller.recordGet("A");
    CHECK(controller.shouldEvaluate());
}

void testFIFOSelection() {
    AdaptiveController controller;
    controller.CreatShadowCache(2);

    // FIFO performs better than LRU on this sequence.
    std::vector<Key> requests = {
        "A", "B", "A", "C", "B"
    };

    for (const Key& key : requests) {
        controller.recordGet(key);
    }

    // Fill the remaining window with hits.
    for (int i = 0; i < 95; ++i) {
        controller.recordGet("B");
    }

    CHECK(controller.shouldEvaluate());
    CHECK(controller.evaluate(PolicyType::LRU) == PolicyType::FIFO);
}

void testLRUSelection() {
    AdaptiveController controller;
    controller.CreatShadowCache(2);

    // LRU performs better than FIFO on this sequence.
    std::vector<Key> requests = {
        "A", "B", "A", "C", "A"
    };

    for (const Key& key : requests) {
        controller.recordGet(key);
    }

    // Fill the remaining window with hits.
    for (int i = 0; i < 95; ++i) {
        controller.recordGet("A");
    }

    CHECK(controller.shouldEvaluate());
    CHECK(controller.evaluate(PolicyType::FIFO) == PolicyType::LRU);
}

void testTieKeepsCurrentPolicy() {
    AdaptiveController controller;
    controller.CreatShadowCache(2);

    for (int i = 0; i < 100; ++i) {
        controller.recordGet("A");
    }

    CHECK(controller.evaluate(PolicyType::FIFO) == PolicyType::FIFO);
    CHECK(controller.evaluate(PolicyType::LRU) == PolicyType::LRU);
    CHECK(controller.evaluate(PolicyType::LFU) == PolicyType::LFU);
}

void testControllerClear() {
    AdaptiveController controller;
    controller.CreatShadowCache(2);

    for (int i = 0; i < 100; ++i) {
        controller.recordGet("A");
    }

    CHECK(controller.shouldEvaluate());

    controller.clear();

    CHECK(!controller.shouldEvaluate());
}

void testLFUSelection() {
    AdaptiveController controller;
    controller.CreatShadowCache(2);

    // LFU performs better than FIFO and LRU.
    std::vector<Key> requests = {
        "A", "A", "B", "C"
    };

    for (const Key& key : requests) {
        controller.recordGet(key);
    }

    // Fill the remaining window.
    for (int i = 0; i < 96; ++i) {
        controller.recordGet("A");
    }

    CHECK(controller.shouldEvaluate());
    CHECK(controller.evaluate(PolicyType::FIFO) == PolicyType::LFU);
}

int main() {
    testWindowAdd();
    testWindowFull();
    testWindowCircularBehavior();
    testWindowClear();
    testInvalidWindowSize();

    testEvaluationTiming();
    testFIFOSelection();
    testLRUSelection();
    testLFUSelection(); 
    testTieKeepsCurrentPolicy();
    testControllerClear();

    return testResult();
}
