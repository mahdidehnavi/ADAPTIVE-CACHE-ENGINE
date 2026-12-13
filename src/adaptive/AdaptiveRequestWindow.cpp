#include "adaptive/AdaptiveRequestWindow.hpp"
#include <stdexcept>
void RollingRequestWindow::add(const Key& key) {
    requests[nextIndex] = key;

    nextIndex = (nextIndex + 1) % W;

    if (count < W) {
        ++count;
    }
}

void RollingRequestWindow::SetWindow(int W) {
    if (W <= 0) {
        throw std::invalid_argument("Invalid window size");
    }

    this->W = W;
    requests.resize(W);

    nextIndex = 0;
    count = 0;
}

std::vector<Key> RollingRequestWindow::getRequests() const {
    std::vector<Key> result;

    int start = isFull() ? nextIndex : 0;

    for (int i = 0; i < count; ++i) {
        int index = (start + i) % W;
        result.push_back(requests[index]);
    }

    return result;
}

bool RollingRequestWindow::isFull() const {
    return count == W;
}

int RollingRequestWindow::size() const {
    return count;
}

void RollingRequestWindow::clear() {
    nextIndex = 0;
    count = 0;
}