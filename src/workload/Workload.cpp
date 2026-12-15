#include "workload/Workload.hpp"

#include <stdexcept>

Workload::Workload(const std::string& name)
    : workloadName(name) {}

void Workload::addPut(const Key& key, Value value) {

    if (key.empty()) {
        throw std::invalid_argument("Workload PUT key cannot be empty");
    }

    requests.push_back({RequestType::PUT, key, value});
}

void Workload::addGet(const Key& key, Value backingValue) {

    if (key.empty()) {
        throw std::invalid_argument("Workload GET key cannot be empty");
    }

    requests.push_back({RequestType::GET, key, backingValue});
}

void Workload::addRemove(const Key& key) {

    if (key.empty()) {
        throw std::invalid_argument("Workload REMOVE key cannot be empty");
    }

    requests.push_back({RequestType::REMOVE, key, 0});
}

const std::string& Workload::getName() const {
    return workloadName;
}

const std::vector<WorkloadRequest>& Workload::getRequests() const {
    return requests;
}

int Workload::size() const {
    return static_cast<int>(requests.size());
}

bool Workload::empty() const {
    return requests.empty();
}

void Workload::clear() {
    requests.clear();
}