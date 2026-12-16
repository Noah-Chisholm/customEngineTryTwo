#pragma once

#include <cmath>
#include <concepts>
#include <algorithm>

namespace Core::Math {

    template <std::floating_point T>
    bool floatingPointEqual(
        T a,
        T b,
        T epsilon = static_cast<T>(0.00001)
    ) {
        return a == b || std::abs(a - b) <= epsilon;
    }

    template <std::floating_point T>
    bool nearlyEqual(
        T a,
        T b,
        T relativeEpsilon = static_cast<T>(0.00001),
        T absoluteEpsilon = static_cast<T>(0.00001)
    ) {
        if (a == b)
            return true;

        if (!std::isfinite(a) || !std::isfinite(b))
            return false;

        T difference = std::abs(a - b);
        T magnitude = std::max(std::abs(a), std::abs(b));

        return difference <= std::max(
            absoluteEpsilon,
            relativeEpsilon * magnitude
        );
    }
}