#pragma once

#include "typing.h"
#include <chrono>

namespace Core {
    class StopWatch {
    public:
        using TimeMs = std::chrono::milliseconds;
    private:
        std::chrono::steady_clock::time_point start;

    public:
        StopWatch();

        TimeMs getElapsed() const;
    };
}