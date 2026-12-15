
#include "cli/CLI.hpp"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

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

        if (args.size() != 2) {
            std::cout << "Usage: CREATE <capacity>\n";
            return;
        }

        try {
            size_t pos = 0;
            int capacity = std::stoi(args[1], &pos);

            if (pos != args[1].size() || capacity <= 0) {
                std::cout << "Invalid capacity.\n";
                return;
            }

            cache.Create(capacity);
            cacheCreated = true;

            std::cout << "Cache created successfully.\n";
            std::cout << "Capacity: " << capacity << '\n';
            std::cout << "Initial policy: FIFO\n";
        }
        catch (const std::exception&) {
            std::cout << "Invalid capacity.\n";
        }
    }
    else {
        std::cout << "Unknown command: " << command << '\n';
        std::cout << "Type HELP to see available commands.\n";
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
    std::cout << "  MODE <FIFO|LRU|ADAPTIVE>\n";
    std::cout << "  CLEAR\n";
    std::cout << "  SEED <workload-type> [parameters]\n";
    std::cout << "  REPLAY\n";
    std::cout << "  COMPARE\n";
    std::cout << "  HELP\n";
    std::cout << "  EXIT\n";
}
