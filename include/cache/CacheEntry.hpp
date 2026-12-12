#pragma once 

#include <string>

using Key   = std::string;
using Value = int;

struct CacheEntry {
    Key   key;
    Value value;
};
