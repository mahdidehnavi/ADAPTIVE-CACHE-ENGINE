#ifndef ADAPTIVE_REQUESTWINDOW
#define ADAPTIVE_REQUESTWINDOW
#include <vector>
#include "cache/CacheEntry.hpp"


class RollingRequestWindow {
private:
    std::vector<Key> requests;
    
    int W=100;
    int nextIndex=0;
    int count=0;

public:
    void add(const Key& key);
    void SetWindow(int W);
    std::vector<Key> getRequests() const;
    bool isFull() const;
    void clear();
    int size()const;
};


#endif /* ADAPTIVE_REQUESTWINDOW */
