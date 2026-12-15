#pragma once

#include <string>
#include <vector>

#include "cache/Cache.hpp"

class CLI {
private:
    Cache cache;

    bool running = true;
    bool cacheCreated = false;

    std::vector<std::string> Tokenize(const std::string& input) const;

    void ProcessCommand(const std::vector<std::string>& args);

    void PrintHelp() const;

public:
    void Run();
};
