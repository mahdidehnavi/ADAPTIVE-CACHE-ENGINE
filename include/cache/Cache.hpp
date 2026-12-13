#ifndef CACHE_HPP
#define CACHE_HPP
#include "policies/ReplacementPolicy.hpp"
#include "adaptive/AdaptiveController.hpp"
#include "policies/FIFOPolicy.hpp"
#include "policies/LRUPolicy.hpp"

#include <unordered_map>
class Cache{

    int capacity;
    ReplacementPolicy * active; 
    LRUPolicy LRU;
    FIFOPolicy FIFO;

    
    
    AdaptiveController contoller;
    std::unordered_map<Key, int> data;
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
    void SetModeAdaptive(); //active adaptive
    void SetActivePolicy(); // taein eshare gar siasat faEal

};

#endif /* CACHE_HPP */
