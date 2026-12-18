#pragma once

#include <string>
#include <vector>

#include "cache/CacheEntry.hpp"

enum PolicyType {FIFO, LRU ,ADAPTIVE, LFU};

class ReplacementPolicy {
public:
    virtual ~ReplacementPolicy() = default;

    virtual void onInsert(const Key& key) = 0; 
    virtual void onAccess(const Key& key) = 0;  
    virtual void onRemove(const Key& key) = 0;  

    virtual bool contains(const Key& key) const = 0;
    
    virtual Key evict() = 0;   

    virtual std::vector<Key> order() const = 0; 

    virtual void        clear() = 0;
    virtual int         size() const = 0;
    virtual std::string name() const = 0;  
};
