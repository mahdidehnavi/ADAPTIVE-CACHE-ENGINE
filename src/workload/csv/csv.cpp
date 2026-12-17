#include "csv/csv.hpp"

#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>




void CSVExporter::AppendComparison(
    const std::string& filePath,
    int cacheCapacity,
    const std::vector<WorkloadComparisonRow>& results
) {

    if (filePath.empty()) {
        throw std::invalid_argument(
            "CSV file path cannot be empty"
        );
    }

    if (cacheCapacity <= 0) {
        throw std::invalid_argument(
            "Cache capacity must be positive"
        );
    }

    if (results.empty()) {
        return;
    }

    namespace fs = std::filesystem;

    const fs::path path(filePath);

    // ساخت پوشه در صورت وجود نداشتن
    if (!path.parent_path().empty()) {
        fs::create_directories(path.parent_path());
    }

    // بررسی اینکه آیا فایل قبلاً ساخته شده است
    const bool writeHeader =
        !fs::exists(path) || fs::file_size(path) == 0;

    // باز کردن فایل در حالت Append
    std::ofstream file(
        path,
        std::ios::out | std::ios::app
    );

    if (!file.is_open()) {
        throw std::runtime_error(
            "Could not open CSV file: " + filePath
        );
    }

    // نوشتن عنوان ستون‌ها فقط یک بار
    if (writeHeader) {

        file
            << "RunTime,"
            << "Workload,"
            << "Algorithm,"
            << "CacheCapacity,"
            << "TotalOperations,"
            << "GETRequests,"
            << "Hits,"
            << "Misses,"
            << "HitRate,"
            << "MissRate,"
            << "Evictions,"
            << "PolicySwitches\n";
    }

    const std::string timestamp = currentTime();

    // ذخیره نتایج هر الگوریتم
    for (const WorkloadComparisonRow& row : results) {

        const WorkloadRunResult& result = row.result;

        double missRate = 0.0;

        if (result.getRequests > 0) {

            missRate =
                100.0 * static_cast<double>(result.misses)
                / static_cast<double>(result.getRequests);
        }

        file
            << escapeCSV(timestamp) << ','
            << escapeCSV(result.workloadName) << ','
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
        throw std::runtime_error(
            "Error while writing CSV file: " + filePath
        );
    }
}