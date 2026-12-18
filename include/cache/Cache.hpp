#ifndef CACHE_HPP
#define CACHE_HPP
#include "policies/ReplacementPolicy.hpp"
#include "adaptive/AdaptiveController.hpp"
#include "policies/FIFOPolicy.hpp"
#include "policies/LRUPolicy.hpp"
#include "policies/LFUPolicy.hpp"
#include <vector>
#include <utility>
#include <string>
#include <unordered_map>

class Cache{

    int capacity=0;
    ReplacementPolicy * active =nullptr; 
    LRUPolicy LRU;
    FIFOPolicy FIFO;
    LFUPolicy LFU;
    PolicyType CacheMode=PolicyType::FIFO;

    
    
    AdaptiveController controller;
    std::unordered_map<Key, int> data;

    int switch_count = 0;

    public:

    int hits = 0;
    int misses = 0;
    int evictions = 0;
    Key lastEvicted;

    void Create(int capacity);
    void Put(Key  key , int value);
    bool Get(const Key& key, int& value);
    bool Remove(Key key);
    void clear();

    void SetModeFIFO();
    void SetModeLRU();
    void SetModeLFU();
    void SetModeAdaptive(); //active adaptive
    void SetActivePolicy(PolicyType type); // taein eshare gar siasat faEal


    std::vector<std::pair<Key, int>> GetEntries() const;
    int                              GetCapacity() const;
    int                              GetSize() const;
    PolicyType                       GetMode() const;
    std::string                      GetActivePolicyName() const;
    int                              GetSwitchCount()const;

};

#endif /* CACHE_HPP */
