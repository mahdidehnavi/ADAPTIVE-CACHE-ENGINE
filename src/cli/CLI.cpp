
#include "cli/CLI.hpp"
#include "csv/csv.hpp"
#include "workload/WorkloadGenerator.hpp"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <iomanip>
#include <string>

void CLI::Run() {
    std::string input;

    std::cout << "================================\n";
    std::cout << "      ADAPTIVE CACHE ENGINE\n";
    std::cout << "================================\n";

    std::cout << "Type HELP to see available commands.\n";

    while (running) {
        std::cout << "\ncache> ";

        if (!std::getline(std::cin, input)) {
            break;
        }

        std::vector<std::string> args = Tokenize(input);

        if (args.empty()) {
            continue;
        }

        ProcessCommand(args);
    }

    std::cout << "Exiting Adaptive Cache Engine...\n";
}

std::vector<std::string> CLI::Tokenize(
    const std::string& input
) const {

    std::vector<std::string> args;
    std::istringstream stream(input);

    std::string token;

    while (stream >> token) {
        args.push_back(token);
    }

    // Commands are case-insensitive.
    std::transform(
        args[0].begin(),
        args[0].end(),
        args[0].begin(),
        [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        }
    );

    return args;
}



void CLI::ProcessCommand(
    const std::vector<std::string>& args
) {
    const std::string& command = args[0];

    if (command == "EXIT") {
        running = false;
    }
    else if (command == "HELP") {
        PrintHelp();
    }
    else if (command == "CREATE") {
        CreateCache(args);
    }
    else if (command == "PUT") {
        Put(args);
    }
    else if (command == "GET") {
        Get(args);
    }
    else if (command == "REMOVE") {
        Remove(args);
    }
    else if (command == "MODE") {
        SetMode(args);
    }
    else if (command == "CLEAR") {
        Clear(args);
    }
    else if (command == "DISPLAY") {
        Display(args);
    }
    else if (command == "STATS") {
        Stats(args);
    }
    else if (command == "REPLAY") {
        ReplayWorkload(args);
    }
    else if (command == "SEED") {
        Seed(args);
    }
    else if (command == "COMPARE") {
        CompareWorkload(args);
    }
    else {
        std::cout << "Unknown command: " << command << '\n';
    }
}


void CLI::CreateCache(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        std::cout << "Usage: CREATE <capacity>\n";
        return;
    }

    int capacity;

    if (!ParseInteger(args[1], capacity) || capacity <= 0) {
        std::cout << "Invalid capacity.\n";
        return;
    }

    cache.Create(capacity);
    cacheCreated = true;

    std::cout << "Cache created successfully.\n";
    std::cout << "Capacity: " << capacity << '\n';
    std::cout << "Initial policy: FIFO\n";
}


void CLI::Put(const std::vector<std::string>& args) {
    if (!RequireCache()) {
        return;
    }

    if (args.size() != 3) {
        std::cout << "Usage: PUT <key> <value>\n";
        return;
    }

    int value;

    if (!ParseInteger(args[2], value)) {
        std::cout << "Invalid value.\n";
        return;
    }

    cache.Put(args[1], value);

    std::cout << "PUT successful: "
              << args[1] << " = " << value << '\n';
}


void CLI::Get(const std::vector<std::string>& args) {
    if (!RequireCache()) {
        return;
    }

    if (args.size() != 2) {
        std::cout << "Usage: GET <key>\n";
        return;
    }

    int value = 0;

    if (cache.Get(args[1], value)) {
        std::cout << "HIT: "
                  << args[1] << " = " << value << '\n';
    }
    else {
        std::cout << "MISS: "
                  << args[1] << " not found.\n";
    }
}
void CLI::Remove(const std::vector<std::string>& args) {
    if (!RequireCache()) {
        return;
    }

    if (args.size() != 2) {
        std::cout << "Usage: REMOVE <key>\n";
        return;
    }

    if (cache.Remove(args[1])) {
        std::cout << "REMOVE successful: "
                  << args[1] << '\n';
    }
    else {
        std::cout << "Key not found: "
                  << args[1] << '\n';
    }
}

bool CLI::RequireCache() const {
    if (!cacheCreated) {
        std::cout << "Error: Create a cache first.\n";
        return false;
    }

    return true;
}

bool CLI::ParseInteger(const std::string& input, int& value) const {
    try {
        size_t pos = 0;

        value = std::stoi(input, &pos);

        return pos == input.size();
    }
    catch (const std::exception&) {
        return false;
    }
}

void CLI::SetMode(const std::vector<std::string>& args) {
    if (!RequireCache()) {
        return;
    }

    if (args.size() != 2) {
        std::cout << "Usage: MODE <FIFO|LRU|ADAPTIVE>\n";
        return;
    }

    std::string mode = args[1];

    // Mode names are case-insensitive.
    std::transform(
        mode.begin(),
        mode.end(),
        mode.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        }
    );

    if (mode == "FIFO") {
        cache.SetModeFIFO();
    }
    else if (mode == "LRU") {
        cache.SetModeLRU();
    }
    else if (mode == "ADAPTIVE") {
        cache.SetModeAdaptive();
    }
    else if (mode == "LFU") {
        cache.SetModeLFU();
    }
    else {
        std::cout << "Invalid mode: " << args[1] << '\n';
        std::cout << "Available modes: FIFO, LRU, LFU, ADAPTIVE\n";
        return;
    }

    std::cout << "Cache mode changed to " << mode << ".\n";
}

void CLI::Clear(const std::vector<std::string>& args) {
    if (!RequireCache()) {
        return;
    }

    if (args.size() != 1) {
        std::cout << "Usage: CLEAR\n";
        return;
    }

    cache.clear();

    std::cout << "Cache cleared successfully.\n";
}

void CLI::Display(const std::vector<std::string>& args) {
    if (!RequireCache()) {
        return;
    }

    if (args.size() != 1) {
        std::cout << "Usage: DISPLAY\n";
        return;
    }

    auto entries = cache.GetEntries();

    if (entries.empty()) {
        std::cout << "Cache is empty.\n";
        return;
    }

    std::cout << "\nCurrent Cache Contents:\n";
    std::cout << "-----------------------\n";

    for (const auto& entry : entries) {
        std::cout << entry.first << " : "
                  << entry.second << '\n';
    }

    std::cout << "-----------------------\n";
    std::cout << "Entries: " << entries.size() << '\n';
}
void CLI::Stats(const std::vector<std::string>& args) {
    if (!RequireCache()) {
        return;
    }

    if (args.size() != 1) {
        std::cout << "Usage: STATS\n";
        return;
    }

    std::string mode;

    switch (cache.GetMode()) {
        case PolicyType::FIFO:
            mode = "FIFO";
            break;

        case PolicyType::LRU:
            mode = "LRU";
            break;

        case PolicyType::ADAPTIVE:
            mode = "ADAPTIVE";
            break;
    }

    int totalRequests = cache.hits + cache.misses;

    double hitRate = 0.0;

    if (totalRequests > 0) {
        hitRate = static_cast<double>(cache.hits)
                / totalRequests * 100.0;
    }

    std::cout << "\n========== CACHE STATS ==========\n";

    std::cout << "Mode: " << mode << '\n';
    std::cout << "Active Policy: "
              << cache.GetActivePolicyName() << '\n';

    std::cout << "Capacity: " << cache.GetCapacity() << '\n';
    std::cout << "Current Size: " << cache.GetSize() << '\n';

    std::cout << "Hits: " << cache.hits << '\n';
    std::cout << "Misses: " << cache.misses << '\n';
    std::cout << "Evictions: " << cache.evictions << '\n';

    std::cout << "Hit Rate: " << hitRate << "%\n";

    std::cout << "Policy Switches: "
              << cache.GetSwitchCount() << '\n';

    std::cout << "=================================\n";
}

void CLI::ReplayWorkload(const std::vector<std::string>& args) {

    if (!workloadCreated) {
        std::cout << "No workload available. Generate one using SEED first.\n";
        return;
    }

    if (!RequireCache()) {
        return;
    }

    if (args.size() != 3 || args[1] != "WORKLOAD") {
        std::cout << "Usage: REPLAY WORKLOAD <FIFO|LRU|ADAPTIVE>\n";
        return;
    }

    PolicyType policy;

    if (args[2] == "FIFO") {
        policy = PolicyType::FIFO;
    }
    else if (args[2] == "LRU") {
        policy = PolicyType::LRU;
    }
    else if (args[2] == "ADAPTIVE") {
        policy = PolicyType::ADAPTIVE;
    }
    else {
        std::cout << "Unknown policy: " << args[2] << '\n';
        return;
    }

    try {
        WorkloadRunResult result = WorkloadRunner::Run(
            currentWorkload,
            cache.GetCapacity(),
            policy
        );

        std::cout << "\n========== REPLAY RESULT ==========\n";
        std::cout << "Workload: " << result.workloadName << '\n';
        std::cout << "Policy: " << result.policyName << '\n';
        std::cout << "Total operations: " << result.totalOperations << '\n';
        std::cout << "GET requests: " << result.getRequests << '\n';
        std::cout << "Hits: " << result.hits << '\n';
        std::cout << "Misses: " << result.misses << '\n';
        std::cout << "Evictions: " << result.evictions << '\n';
        std::cout << "Policy switches: " << result.policySwitches << '\n';
        std::cout << "Hit rate: " << result.hitRate << "%\n";
        std::cout << "===================================\n";
    }
    catch (const std::exception& e) {
        std::cout << "Replay error: " << e.what() << '\n';
    }
}

void CLI::Seed(const std::vector<std::string>& args) {

    if (!RequireCache()) return;

    if (args.size() < 2) {
        std::cout << "Usage: SEED <REPEATED|SEQUENTIAL|CHANGING|RANDOM>\n";
        return;
    }

    const std::string& type = args[1];

    try {
        Workload newWorkload;

        if (type == "RANDOM") {

            if (args.size() != 5) {
                std::cout << "Usage: SEED RANDOM <requestCount> <keyCount> <seed>\n";
                return;
            }

            int requestCount, keyCount, seed;

            if (!ParseInteger(args[2], requestCount) ||
                !ParseInteger(args[3], keyCount) ||
                !ParseInteger(args[4], seed) ||
                requestCount <= 0 || keyCount <= 0 || seed < 0) {
                std::cout << "Invalid parameters.\n";
                return;
            }

            newWorkload = WorkloadGenerator::GenerateRandom(
                requestCount, keyCount, static_cast<unsigned int>(seed)
            );
        }
        else {
            if (args.size() != 3) {
                std::cout << "Invalid number of parameters.\n";
                return;
            }

            int parameter;

            if (!ParseInteger(args[2], parameter) || parameter <= 0) {
                std::cout << "Invalid parameter.\n";
                return;
            }

            if (type == "REPEATED") {
                newWorkload = WorkloadGenerator::GenerateRepeatedHotSet(4, parameter);
            }
            else if (type == "SEQUENTIAL") {
                newWorkload = WorkloadGenerator::GenerateSequentialScan(
                    cache.GetCapacity(), parameter
                );
            }
            else if (type == "CHANGING") {
                newWorkload = WorkloadGenerator::GenerateChangingHotSet(4, parameter);
            }
            else {
                std::cout << "Unknown workload type: " << type << '\n';
                return;
            }
        }

        currentWorkload = newWorkload;
        workloadCreated = true;

        std::cout << "Workload generated successfully.\n";
        std::cout << "Name: " << currentWorkload.getName() << '\n';
        std::cout << "Total requests: " << currentWorkload.size() << '\n';
    }
    catch (const std::exception& e) {
        std::cout << "Error generating workload: " << e.what() << '\n';
    }
}

void CLI::CompareWorkload(const std::vector<std::string>& args) {

    if (!workloadCreated) {
        std::cout << "No workload available. Generate one using SEED first.\n";
        return;
    }

    if (!RequireCache()) {
        return;
    }

    if (args.size() != 1) {
        std::cout << "Usage: COMPARE\n";
        return;
    }

    try {
        std::vector<WorkloadComparisonRow> results =
            WorkloadComparator::Compare(
                currentWorkload,
                cache.GetCapacity()
            );

        std::cout << "\n========== WORKLOAD COMPARISON ==========\n";
        std::cout << "Workload: " << currentWorkload.getName() << '\n';
        std::cout << "Total operations: " << currentWorkload.size() << "\n\n";

        std::cout << std::left
                  << std::setw(12) << "Policy"
                  << std::setw(10) << "Hits"
                  << std::setw(10) << "Misses"
                  << std::setw(12) << "Evictions"
                  << std::setw(12) << "Switches"
                  << "Hit Rate\n";

        std::cout << std::string(66, '-') << '\n';

        for (const auto& row : results) {
            const auto& result = row.result;

            std::cout << std::left
                      << std::setw(12) << result.policyName
                      << std::setw(10) << result.hits
                      << std::setw(10) << result.misses
                      << std::setw(12) << result.evictions
                      << std::setw(12) << result.policySwitches
                      << std::fixed << std::setprecision(2)
                      << result.hitRate << "%\n";
        }

        CSVExporter::AppendComparison(
            "results/comparison.csv",
            cache.GetCapacity(),
            results
        );

        std::cout << "\nResults exported to results/comparison.csv\n";

        std::cout << "==========================================\n";
    }
    catch (const std::exception& e) {
        std::cout << "Comparison error: " << e.what() << '\n';
    }
}

void CLI::PrintHelp() const {

    std::cout << "\nAvailable commands:\n";

    std::cout << "  CREATE <capacity>\n";
    std::cout << "  PUT <key> <value>\n";
    std::cout << "  GET <key>\n";
    std::cout << "  REMOVE <key>\n";
    std::cout << "  DISPLAY\n";
    std::cout << "  STATS\n";
    std::cout << "  Usage: MODE <FIFO|LRU|LFU|ADAPTIVE>\n";;
    std::cout << "  CLEAR\n";
    std::cout << "  SEED REPEATED <requestCount>\n";
    std::cout << "  SEED SEQUENTIAL <scanLength>\n";
    std::cout << "  SEED CHANGING <requestsPerPhase>\n";
    std::cout << "  SEED RANDOM <requestCount> <keyCount> <seed>\n";
    std::cout << "  REPLAY WORKLOAD <FIFO|LRU|ADAPTIVE>\n";
    std::cout << "  COMPARE\n";
    std::cout << "  HELP\n";
    std::cout << "  EXIT\n";
}
