#ifndef ADAPTIVE_CONTROLLER
#define ADAPTIVE_CONTROLLER

#include "adaptive/AdaptiveRequestWindow.hpp"
#include "adaptive/ShadowCache.hpp"

class AdaptiveController {
private:
    RollingRequestWindow window;

    ShadowCache shadowFIFO;
    ShadowCache shadowLRU;

    int E;
    int requestsSinceEvaluation;

public:

    void CreatShadowCache(int capacity);
    void recordGet(const Key& key);

    bool shouldEvaluate() const;

    PolicyType evaluate();

    void clear();
};

#endif /* ASAPTIVE_CONTROLLER */
