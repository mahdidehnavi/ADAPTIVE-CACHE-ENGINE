
#include "TestUtil.hpp"
#include "cli/CLI.hpp"

#include <iostream>
#include <sstream>
#include <string>

class CLITest {
private:
    std::ostringstream output;

public:
    std::string RunCommands(const std::string& commands) {
        std::istringstream input(commands);

        auto* oldIn = std::cin.rdbuf(input.rdbuf());
        auto* oldOut = std::cout.rdbuf(output.rdbuf());

        CLI cli;
        cli.Run();

        std::cin.rdbuf(oldIn);
        std::cout.rdbuf(oldOut);

        return output.str();
    }
};

void testCreateCache() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 3\nEXIT\n"
    );

    CHECK(result.find("Cache created successfully.") != std::string::npos);
    CHECK(result.find("Capacity: 3") != std::string::npos);
}

void testPutAndGet() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 3\n"
        "PUT A 100\n"
        "GET A\n"
        "EXIT\n"
    );

    CHECK(result.find("PUT successful: A = 100") != std::string::npos);
    CHECK(result.find("HIT: A = 100") != std::string::npos);
}

void testGetMiss() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 3\n"
        "GET A\n"
        "EXIT\n"
    );

    CHECK(result.find("MISS: A not found.") != std::string::npos);
}

void testRemove() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 3\n"
        "PUT A 100\n"
        "REMOVE A\n"
        "GET A\n"
        "EXIT\n"
    );

    CHECK(result.find("REMOVE successful: A") != std::string::npos);
    CHECK(result.find("MISS: A not found.") != std::string::npos);
}


void testModeCommands() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 3\n"
        "MODE LRU\n"
        "MODE ADAPTIVE\n"
        "MODE FIFO\n"
        "EXIT\n"
    );

    CHECK(result.find("Cache mode changed to LRU.") != std::string::npos);
    CHECK(result.find("Cache mode changed to ADAPTIVE.") != std::string::npos);
    CHECK(result.find("Cache mode changed to FIFO.") != std::string::npos);
}

void testClearCommand() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 3\n"
        "PUT A 100\n"
        "CLEAR\n"
        "DISPLAY\n"
        "EXIT\n"
    );

    CHECK(result.find("Cache cleared successfully.") != std::string::npos);
    CHECK(result.find("Cache is empty.") != std::string::npos);
}

void testDisplayCommand() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 3\n"
        "PUT A 100\n"
        "PUT B 200\n"
        "DISPLAY\n"
        "EXIT\n"
    );

    CHECK(result.find("A : 100") != std::string::npos);
    CHECK(result.find("B : 200") != std::string::npos);
    CHECK(result.find("Entries: 2") != std::string::npos);
}

void testStatsCommand() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 3\n"
        "PUT A 100\n"
        "GET A\n"
        "GET B\n"
        "STATS\n"
        "EXIT\n"
    );

    CHECK(result.find("Hits: 1") != std::string::npos);
    CHECK(result.find("Misses: 1") != std::string::npos);
    CHECK(result.find("Capacity: 3") != std::string::npos);
    CHECK(result.find("Current Size: 1") != std::string::npos);
}

void testInvalidCreate() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 0\n"
        "EXIT\n"
    );

    CHECK(result.find("Invalid capacity") != std::string::npos);
}

void testGetBeforeCreate() {
    CLITest test;
    std::string result = test.RunCommands(
        "GET A\n"
        "EXIT\n"
    );

    CHECK(result.find("Create a cache first") != std::string::npos);
}

void testInvalidMode() {
    CLITest test;
    std::string result = test.RunCommands(
        "CREATE 3\n"
        "MODE UNKNOWN\n"
        "EXIT\n"
    );

    CHECK(result.find("Invalid mode") != std::string::npos);
}

void testUnknownCommand() {
    CLITest test;
    std::string result = test.RunCommands(
        "UNKNOWN\n"
        "EXIT\n"
    );

    CHECK(result.find("Unknown command") != std::string::npos);
}   
void testFullSystemIntegration() {
    CLITest test;

    std::string result = test.RunCommands(
        "CREATE 4\n"
        "MODE ADAPTIVE\n"
        "SEED REPEATED 20\n"
        "REPLAY WORKLOAD ADAPTIVE\n"
        "STATS\n"
        "COMPARE\n"
        "EXIT\n"
    );

    // Cache creation and mode
    CHECK(result.find("Cache created successfully.") != std::string::npos);
    CHECK(result.find("ADAPTIVE") != std::string::npos);

    // Workload generation
    CHECK(result.find("Workload generated successfully.") != std::string::npos);
    CHECK(result.find("Repeated Hot Set") != std::string::npos);
    CHECK(result.find("Total requests: 20") != std::string::npos);

    // Replay and statistics
    CHECK(result.find("Hits:") != std::string::npos);
    CHECK(result.find("Misses:") != std::string::npos);

    // Policy comparison
    CHECK(result.find("FIFO") != std::string::npos);
    CHECK(result.find("LRU") != std::string::npos);

    CHECK(result.find("Total operations: 20") != std::string::npos);
    CHECK(result.find("GET requests: 20") != std::string::npos);
    CHECK(result.find("Hits: 16") != std::string::npos);
    CHECK(result.find("Misses: 4") != std::string::npos);
    CHECK(result.find("Evictions: 0") != std::string::npos);
    CHECK(result.find("Hit rate: 80%") != std::string::npos);

    CHECK(result.find("Current Size: 0") != std::string::npos);
    CHECK(result.find("Policy Switches: 0") != std::string::npos);
}

int main() {
    testCreateCache();
    testPutAndGet();
    testGetMiss();
    testRemove();
    testModeCommands();
    testClearCommand();
    testDisplayCommand();
    testStatsCommand();
    testInvalidCreate();
    testGetBeforeCreate();
    testInvalidMode();
    testUnknownCommand();
    testFullSystemIntegration();

    return testResult();
}
