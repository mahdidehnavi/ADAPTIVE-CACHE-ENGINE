#include "cache/Cache.hpp"
#include <stdexcept>

void Cache::Create(int capacity) {
    if (capacity <= 0) {
        throw std::invalid_argument("Cache capacity must be positive");
    }

    this->capacity = capacity;

    data.clear();
    FIFO.clear();
    LRU.clear();
    LFU.clear();

    controller.CreatShadowCache(capacity);

    active = &FIFO;
    CacheMode = PolicyType::FIFO;
    switch_count = 0;

    hits = 0;
    misses = 0;
    evictions = 0;
    lastEvicted = Key{};
}

void Cache::Put(Key key, int value) {
    if (active == nullptr) {
        throw std::logic_error("Cache has not been created");
    }

    auto it = data.find(key);

    // Key already exists
    if (it != data.end()) {
        it->second = value;

        FIFO.onAccess(key);
        LRU.onAccess(key);

        return;
    }

    // Cache is full
    if (static_cast<int>(data.size()) >= capacity) {
        Key victim = active->evict();

        data.erase(victim);

       // Remove victim from all policies.
        // The active policy has already evicted it.
        FIFO.onRemove(victim);
        LRU.onRemove(victim);
        LFU.onRemove(victim);

        ++evictions;
        lastEvicted = victim;
    }

    // Insert new key
    data[key] = value;

    FIFO.onInsert(key);
    LRU.onInsert(key);
    LFU.onInsert(key);
}
bool Cache::Get(const Key& key, int& value) {

    if (CacheMode == PolicyType::ADAPTIVE) {
        controller.recordGet(key);
    }

    auto it = data.find(key);

    if (it == data.end()) {
        ++misses;
    }
    else {
        ++hits;
        value = it->second;

        FIFO.onAccess(key);
        LRU.onAccess(key);
        LFU.onAccess(key);
    }

    if (CacheMode == PolicyType::ADAPTIVE &&
        controller.shouldEvaluate()) {

        PolicyType currentPolicy;

        if (active == &FIFO) {
            currentPolicy = PolicyType::FIFO;
        }
        else if (active == &LRU) {
            currentPolicy = PolicyType::LRU;
        }
        else {
            currentPolicy = PolicyType::LFU;
        }

        PolicyType selectedPolicy =
            controller.evaluate(currentPolicy);

        if (selectedPolicy != currentPolicy) {
            SetActivePolicy(selectedPolicy);
            ++switch_count;
        }
    }

    return it != data.end();
}
bool Cache::Remove(Key key) {
    if (active == nullptr) {
        throw std::logic_error("Cache has not been created");
    }

    auto it = data.find(key);

    if (it == data.end()) {
        return false;
    }

    data.erase(it);

    FIFO.onRemove(key);
    LRU.onRemove(key);
    LFU.onRemove(key);

    return true;
}
int Cache::GetSwitchCount()const{
    return this->switch_count;
}

void Cache::clear(){
    FIFO.clear();
    LRU.clear();
    LFU.clear();
    data.clear();
    controller.clear();
    hits = 0;
    misses = 0;
    evictions = 0;
    switch_count = 0;
    lastEvicted = Key{};
}
void Cache::SetModeFIFO(){
    this->CacheMode=PolicyType::FIFO;
    active=&FIFO;
}
void Cache::SetModeLRU(){
    this->CacheMode=PolicyType::LRU;
    active=&LRU;
}
void Cache::SetModeAdaptive(){ //active adaptive
    this->CacheMode=PolicyType::ADAPTIVE;
}
void Cache::SetActivePolicy(PolicyType type){ // taein eshare gar siasat faEal 
    switch (type){
    case PolicyType::FIFO:
        active = &FIFO;
        break;
    case PolicyType::LRU:
        active = &LRU;
        break;
    case PolicyType::LFU:
        active = &LFU;
        break;
    }
}

void Cache::SetModeLFU() {
    CacheMode = PolicyType::LFU;
    active = &LFU;
}

std::vector<std::pair<Key, int>> Cache::GetEntries() const {
    std::vector<std::pair<Key, int>> entries;

    if (active == nullptr) {
        return entries;
    }

    std::vector<Key> keys = active->order();

    for (const Key& key : keys) {
        auto it = data.find(key);

        if (it != data.end()) {
            entries.push_back({key, it->second});
        }
    }

    return entries;
}


int Cache::GetCapacity() const {
    return capacity;
}


int Cache::GetSize() const {
    return static_cast<int>(data.size());
}


PolicyType Cache::GetMode() const {
    return CacheMode;
}


std::string Cache::GetActivePolicyName() const {
    if (active == nullptr) {
        return "NONE";
    }

    return active->name();
}