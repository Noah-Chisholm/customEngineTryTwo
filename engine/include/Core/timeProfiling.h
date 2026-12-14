#pragma once

#include "typing.h"

namespace Core {
    class StopWatch {
    private:
        std::chrono::steady_clock::time_point start;

    public:
        StopWatch();

        TimeMs getElapsed() const;
    };
}