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

    active = &FIFO;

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

        // Remove the victim from the inactive policy too
        if (active == &FIFO) {
            LRU.onRemove(victim);
        } else {
            FIFO.onRemove(victim);
        }

        ++evictions;
        lastEvicted = victim;
    }

    // Insert new key
    data[key] = value;

    FIFO.onInsert(key);
    LRU.onInsert(key);
}
 bool Cache::Get(const Key& key, int& value){
    if (active == nullptr) {
        throw std::logic_error("Cache has not been created");
    }

    auto it = data.find(key);

    if (it == data.end()) {
        ++misses;
        return false;
    }

    value=it->second;
    ++hits;

    FIFO.onAccess(key);
    LRU.onAccess(key);

    return true;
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

    return true;
}
void Cache::clear(){

}
void Cache::SetModeFIFO(){
    active=&FIFO;
}
void Cache::SetModeLRU(){
    active=&LRU;
}
void Cache::SetModeAdaptive(){ //active adaptive

}
void Cache::SetActivePolicy(){ // taein eshare gar siasat faEal

}
