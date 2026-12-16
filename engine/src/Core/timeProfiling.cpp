#include <chrono>

#include "Core/timeProfiling.h"

using namespace Core;

StopWatch::StopWatch() {
    start = std::chrono::steady_clock::now();
}

StopWatch::TimeMs StopWatch::getElapsed() const {
    return std::chrono::duration_cast<TimeMs>(
        std::chrono::steady_clock::now() - start
    );
}