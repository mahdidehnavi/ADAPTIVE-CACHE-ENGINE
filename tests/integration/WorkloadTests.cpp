
#include "workload/Workload.hpp"
#include "workload/WorkloadGenerator.hpp"
#include "workload/WorkloadRunner.hpp"
#include "workload/WorkloadComparator.hpp"
#include "TestUtil.hpp"

#include <stdexcept>
#include <vector>

// ==========================================
// Workload tests
// ==========================================

void testWorkloadCreation() {
    Workload workload("Test Workload");

    CHECK(workload.getName() == "Test Workload");
    CHECK(workload.empty());
    CHECK(workload.size() == 0);
}

void testWorkloadAddRequests() {
    Workload workload("Test");

    workload.addPut("A", 10);
    workload.addGet("B", 20);
    workload.addRemove("C");

    CHECK(workload.size() == 3);
    CHECK(!workload.empty());

    const auto& requests = workload.getRequests();

    CHECK(requests[0].type == RequestType::PUT);
    CHECK(requests[0].key == "A");
    CHECK(requests[0].value == 10);

    CHECK(requests[1].type == RequestType::GET);
    CHECK(requests[1].key == "B");
    CHECK(requests[1].value == 20);

    CHECK(requests[2].type == RequestType::REMOVE);
    CHECK(requests[2].key == "C");
}

void testWorkloadClear() {
    Workload workload;

    workload.addPut("A", 10);
    workload.addGet("B");

    workload.clear();

    CHECK(workload.empty());
    CHECK(workload.size() == 0);
    CHECK(workload.getRequests().empty());
}

void testEmptyKeysRejected() {
    Workload workload;

    bool putException = false;
    bool getException = false;
    bool removeException = false;

    try {
        workload.addPut("", 10);
    }
    catch (const std::invalid_argument&) {
        putException = true;
    }

    try {
        workload.addGet("");
    }
    catch (const std::invalid_argument&) {
        getException = true;
    }

    try {
        workload.addRemove("");
    }
    catch (const std::invalid_argument&) {
        removeException = true;
    }

    CHECK(putException);
    CHECK(getException);
    CHECK(removeException);
}

// ==========================================
// WorkloadGenerator tests
// ==========================================

void testRepeatedHotSetGenerator() {
    Workload workload =
        WorkloadGenerator::GenerateRepeatedHotSet(4, 20, 1);

    CHECK(workload.getName() == "Repeated Hot Set");
    CHECK(workload.size() == 20);

    for (const auto& request : workload.getRequests()) {
        CHECK(request.type == RequestType::GET);
    }
}

void testSequentialScanGenerator() {
    Workload workload =
        WorkloadGenerator::GenerateSequentialScan(3, 5, 2);

    // 2 PUT + 5 GET + 2 GET
    CHECK(workload.size() == 9);

    const auto& requests = workload.getRequests();

    CHECK(requests[0].type == RequestType::PUT);
    CHECK(requests[1].type == RequestType::PUT);

    CHECK(requests[2].type == RequestType::GET);
    CHECK(requests[3].type == RequestType::GET);
    CHECK(requests[4].type == RequestType::GET);
    CHECK(requests[5].type == RequestType::GET);
    CHECK(requests[6].type == RequestType::GET);

    CHECK(requests[7].type == RequestType::GET);
    CHECK(requests[8].type == RequestType::GET);
}

void testChangingHotSetGenerator() {
    Workload workload =
        WorkloadGenerator::GenerateChangingHotSet(4, 10, 1);

    // 10 + 10 + 4
    CHECK(workload.size() == 24);
    CHECK(workload.getName() == "Changing Hot Set");

    for (const auto& request : workload.getRequests()) {
        CHECK(request.type == RequestType::GET);
    }

    const auto& requests = workload.getRequests();

    CHECK(requests[0].key == "A");
    CHECK(requests[1].key == "B");
    CHECK(requests[10].key == "W");
    CHECK(requests[11].key == "X");
}

void testRandomGenerator() {
    Workload first =
        WorkloadGenerator::GenerateRandom(100, 10, 42);

    Workload second =
        WorkloadGenerator::GenerateRandom(100, 10, 42);

    CHECK(first.size() == 100);
    CHECK(second.size() == 100);

    const auto& firstRequests = first.getRequests();
    const auto& secondRequests = second.getRequests();

    for (int i = 0; i < first.size(); ++i) {
        CHECK(firstRequests[i].type == secondRequests[i].type);
        CHECK(firstRequests[i].key == secondRequests[i].key);
        CHECK(firstRequests[i].value == secondRequests[i].value);
    }
}

void testInvalidGeneratorArguments() {
    bool repeatedException = false;
    bool scanException = false;
    bool changingException = false;
    bool randomException = false;

    try {
        WorkloadGenerator::GenerateRepeatedHotSet(4, 0);
    }
    catch (const std::invalid_argument&) {
        repeatedException = true;
    }

    try {
        WorkloadGenerator::GenerateSequentialScan(0, 10);
    }
    catch (const std::invalid_argument&) {
        scanException = true;
    }

    try {
        WorkloadGenerator::GenerateChangingHotSet(4, 0);
    }
    catch (const std::invalid_argument&) {
        changingException = true;
    }

    try {
        WorkloadGenerator::GenerateRandom(10, 0, 1);
    }
    catch (const std::invalid_argument&) {
        randomException = true;
    }

    CHECK(repeatedException);
    CHECK(scanException);
    CHECK(changingException);
    CHECK(randomException);
}

// ==========================================
// WorkloadRunner tests
// ==========================================

void testRunnerBasicStatistics() {
    Workload workload("Runner Test");

    workload.addPut("A", 10);
    workload.addPut("B", 20);

    workload.addGet("A");
    workload.addGet("B");
    workload.addGet("C");
    workload.addGet("B");
    workload.addGet("A");

    WorkloadRunResult result = WorkloadRunner::Run(
        workload,
        2,
        PolicyType::FIFO
    );

    CHECK(result.workloadName == "Runner Test");
    CHECK(result.policyName == "FIFO");

    CHECK(result.totalOperations == 7);
    CHECK(result.getRequests == 5);

    CHECK(result.hits == 3);
    CHECK(result.misses == 2);
    CHECK(result.evictions == 2);

    CHECK(result.policySwitches == 0);
    CHECK(result.hitRate == 60.0);
}

void testRunnerWithoutLoadOnMiss() {
    Workload workload("No Load Test");

    workload.addPut("A", 10);
    workload.addGet("A");
    workload.addGet("B");
    workload.addGet("A");

    WorkloadRunResult result = WorkloadRunner::Run(
        workload,
        2,
        PolicyType::FIFO,
        false
    );

    CHECK(result.hits == 2);
    CHECK(result.misses == 1);
    CHECK(result.evictions == 0);

    CHECK(result.getRequests == 3);
    CHECK(result.hitRate > 66.66);
    CHECK(result.hitRate < 66.67);
}

void testRunnerPolicyNames() {
    CHECK(WorkloadRunner::PolicyName(PolicyType::FIFO) == "FIFO");
    CHECK(WorkloadRunner::PolicyName(PolicyType::LRU) == "LRU");
    CHECK(WorkloadRunner::PolicyName(PolicyType::ADAPTIVE) == "ADAPTIVE");
}

void testRunnerInvalidCapacity() {
    Workload workload("Invalid Capacity");

    bool exceptionThrown = false;

    try {
        WorkloadRunner::Run(
            workload,
            0,
            PolicyType::FIFO
        );
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    CHECK(exceptionThrown);
}

// ==========================================
// WorkloadComparator tests
// ==========================================

void testComparator() {
    Workload workload =
        WorkloadGenerator::GenerateRepeatedHotSet(4, 20);

    std::vector<WorkloadComparisonRow> results =
        WorkloadComparator::Compare(workload, 4);

    CHECK(results.size() == 4);
    CHECK(results[0].policy == PolicyType::FIFO);
    CHECK(results[1].policy == PolicyType::LRU);
    CHECK(results[2].policy == PolicyType::LFU);
    CHECK(results[3].policy == PolicyType::ADAPTIVE);
    
    for (const auto& row : results) {
        CHECK(row.result.totalOperations == 20);
        CHECK(row.result.getRequests == 20);
        CHECK(row.result.hitRate >= 0.0);
        CHECK(row.result.hitRate <= 100.0);
    }
}

void testComparatorInvalidCapacity() {
    Workload workload("Invalid");

    bool exceptionThrown = false;

    try {
        WorkloadComparator::Compare(workload, -1);
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    CHECK(exceptionThrown);
}

// ==========================================
// Main
// ==========================================

int main() {
    testWorkloadCreation();
    testWorkloadAddRequests();
    testWorkloadClear();
    testEmptyKeysRejected();

    testRepeatedHotSetGenerator();
    testSequentialScanGenerator();
    testChangingHotSetGenerator();
    testRandomGenerator();
    testInvalidGeneratorArguments();

    testRunnerBasicStatistics();
    testRunnerWithoutLoadOnMiss();
    testRunnerPolicyNames();
    testRunnerInvalidCapacity();

    testComparator();
    testComparatorInvalidCapacity();

    return testResult();
}
