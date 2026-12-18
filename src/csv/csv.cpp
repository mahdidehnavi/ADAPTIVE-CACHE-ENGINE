#include "csv/csv.hpp"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {

std::string EscapeCSV(const std::string& value) {
    std::string result = "\"";

    for (char ch : value) {
        if (ch == '"') {
            result += "\"\"";
        } else {
            result += ch;
        }
    }

    result += "\"";
    return result;
}

std::string GetTimestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time =
        std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};

#ifdef _WIN32
    localtime_s(&localTime, &time);
#else
    localtime_r(&time, &localTime);
#endif

    std::ostringstream stream;
    stream << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");

    return stream.str();
}

std::string GetRunID() {
    const auto now = std::chrono::system_clock::now();

    const auto micros =
        std::chrono::duration_cast<std::chrono::microseconds>(
            now.time_since_epoch()
        ).count();

    return std::to_string(micros);
}

}

void CSVExporter::AppendComparison(
    const std::string& filePath,
    int cacheCapacity,
    const std::vector<WorkloadComparisonRow>& results
) {
    if (filePath.empty()) {
        throw std::invalid_argument("CSV path cannot be empty.");
    }

    if (cacheCapacity <= 0) {
        throw std::invalid_argument("Cache capacity must be positive.");
    }

    if (results.empty()) {
        return;
    }

    namespace fs = std::filesystem;

    const fs::path path(filePath);

    if (!path.parent_path().empty()) {
        fs::create_directories(path.parent_path());
    }

    const bool writeHeader =
        !fs::exists(path) || fs::file_size(path) == 0;

    std::ofstream file(path, std::ios::out | std::ios::app);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open CSV file: " + filePath
        );
    }

    if (writeHeader) {
        file
            << "Run_ID,Timestamp,Workload_Name,Policy,"
            << "Cache_Capacity,Total_Operations,GET_Requests,"
            << "Hits,Misses,Hit_Rate,Evictions,Policy_Switches\n";
    }

    const std::string runID = GetRunID();
    const std::string timestamp = GetTimestamp();

    for (const auto& row : results) {
        const auto& result = row.result;

        file
            << EscapeCSV(runID) << ','
            << EscapeCSV(timestamp) << ','
            << EscapeCSV(result.workloadName) << ','
            << EscapeCSV(result.policyName) << ','
            << cacheCapacity << ','
            << result.totalOperations << ','
            << result.getRequests << ','
            << result.hits << ','
            << result.misses << ','
            << std::fixed << std::setprecision(2)
            << result.hitRate << ','
            << result.evictions << ','
            << result.policySwitches
            << '\n';
    }

    file.flush();

    if (!file.good()) {
        throw std::runtime_error("CSV writing failed.");
    }
}
