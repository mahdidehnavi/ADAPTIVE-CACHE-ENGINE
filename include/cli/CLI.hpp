
#pragma once

#include <string>
#include <vector>

#include "cache/Cache.hpp"
#include "workload/Workload.hpp"
#include "workload/WorkloadRunner.hpp"
#include "workload/WorkloadComparator.hpp"

class CLI {
private:
    Cache cache;

    // Workload
    Workload currentWorkload;
    bool workloadCreated = false;

    bool running = true;
    bool cacheCreated = false;

    // Input processing
    std::vector<std::string> Tokenize(const std::string& input) const;

    void ProcessCommand(const std::vector<std::string>& args);

    // Command handlers
    void CreateCache(const std::vector<std::string>& args);
    void Put(const std::vector<std::string>& args);
    void Get(const std::vector<std::string>& args);
    void Remove(const std::vector<std::string>& args);
    void SetMode(const std::vector<std::string>& args);
    void Clear(const std::vector<std::string>& args);
    void Display(const std::vector<std::string>& args);
    void Stats(const std::vector<std::string>& args);
    void ReplayWorkload(const std::vector<std::string>& args);
    void Seed(const std::vector<std::string>& args);
    void CompareWorkload(const std::vector<std::string>& args);
    // Utilities
    bool RequireCache() const;
    bool ParseInteger(const std::string& input, int& value) const;

    void PrintHelp() const;

public:
    void Run();
};
