#ifndef ADAPTIVE_CONTROLLER
#define ADAPTIVE_CONTROLLER

#include "adaptive/AdaptiveRequestWindow.hpp"
#include "adaptive/ShadowCache.hpp"

class AdaptiveController {
private:
    RollingRequestWindow window;

    ShadowCache shadowFIFO;
    ShadowCache shadowLRU;
    ShadowCache shadowLFU;

    int E=25;
    int requestsSinceEvaluation=0;

public:

    void CreatShadowCache(int capacity);
    void recordGet(const Key& key);

    bool shouldEvaluate() const;

    PolicyType evaluate(PolicyType );

    void clear();
};

#endif /* ASAPTIVE_CONTROLLER */
