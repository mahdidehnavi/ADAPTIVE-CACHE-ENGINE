#pragma once

#include <string>
#include <vector>
#include "cache/CacheEntry.hpp"

enum class RequestType {
    PUT,
    GET,
    REMOVE
};

struct WorkloadRequest {
    RequestType type;
    Key key;
    Value value = 0;
};

class Workload {
    private:
        std::string workloadName;
        std::vector<WorkloadRequest> requests;

    public:
        explicit Workload(const std::string& name = "Unnamed Workload");

        void addPut(const Key& key, Value value);
        void addGet(const Key& key, Value backingValue = 0);
        void addRemove(const Key& key);

        const std::string& getName() const;
        const std::vector<WorkloadRequest>& getRequests() const;

        int size() const;
        bool empty() const;
        void clear();
    };