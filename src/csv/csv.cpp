#include "csv/csv.hpp"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

std::string escapeCSV(const std::string& value) {
    std::string escaped = "\"";
    for (char ch : value) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped += ch;
        }
    }
    escaped += "\"";
    return escaped;
}

std::string currentTimestamp() {
    const std::time_t now = std::time(nullptr);
    std::tm localTime{};

#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif

    std::ostringstream stream;
    stream << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return stream.str();
}

std::string makeRunId() {
    const auto now = std::chrono::system_clock::now();
    const auto micros = std::chrono::duration_cast<std::chrono::microseconds>(
        now.time_since_epoch()
    ).count();
    return std::to_string(micros);
}

std::string workloadDescription(const std::string& name) {
    if (name == "Repeated Hot Set") {
        return "Repeated GETs from A, B, C and D; A and B occur more often";
    }
    if (name == "Sequential Scan") {
        return "Preload hot keys, GET unique scan keys once, then GET hot keys again";
    }
    if (name == "Changing Hot Set") {
        return "GET A-D first, then switch access pattern to W-Z, then check W-Z";
    }
    return "Custom workload";
}

} // namespace

void CSVExporter::AppendComparison(
    const std::string& filePath,
    int cacheCapacity,
    const std::vector<WorkloadComparisonRow>& results
) {
    if (filePath.empty()) {
        throw std::invalid_argument("CSV file path cannot be empty");
    }
    if (cacheCapacity <= 0) {
        throw std::invalid_argument("Cache capacity must be positive");
    }
    if (results.empty()) {
        return;
    }

    namespace fs = std::filesystem;
    const fs::path path(filePath);

    if (!path.parent_path().empty()) {
        fs::create_directories(path.parent_path());
    }

    const bool writeHeader = !fs::exists(path) || fs::file_size(path) == 0;
    std::ofstream file(path, std::ios::out | std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open CSV file: " + filePath);
    }

    if (writeHeader) {
        file
            << "Run_ID,Run_Timestamp,Workload_Name,Workload_Description,"
            << "Algorithm_Name,Cache_Capacity_Entries,Total_Operations_Count,"
            << "GET_Requests_Count,Cache_Hits_Count,Cache_Misses_Count,"
            << "Hit_Rate_Percent,Miss_Rate_Percent,Evictions_Count,"
            << "Adaptive_Policy_Switches_Count\n";
    }

    const std::string runId = makeRunId();
    const std::string timestamp = currentTimestamp();

    for (const WorkloadComparisonRow& row : results) {
        const WorkloadRunResult& result = row.result;

        const double missRate = result.getRequests > 0
            ? 100.0 * static_cast<double>(result.misses)
                / static_cast<double>(result.getRequests)
            : 0.0;

        file
            << escapeCSV(runId) << ','
            << escapeCSV(timestamp) << ','
            << escapeCSV(result.workloadName) << ','
            << escapeCSV(workloadDescription(result.workloadName)) << ','
            << escapeCSV(result.policyName) << ','
            << cacheCapacity << ','
            << result.totalOperations << ','
            << result.getRequests << ','
            << result.hits << ','
            << result.misses << ','
            << std::fixed << std::setprecision(2)
            << result.hitRate << ','
            << missRate << ','
            << result.evictions << ','
            << result.policySwitches
            << '\n';
    }

    file.flush();
    if (!file.good()) {
        throw std::runtime_error("Error while writing CSV file: " + filePath);
    }
}
