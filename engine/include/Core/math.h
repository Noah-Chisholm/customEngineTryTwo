#pragma once

#include "Core/typing.h"

#include <cmath>
#include <concepts>
#include <algorithm>
#include <numbers>
#include <cassert>
#include <limits>
#include <string>
#include <string_view>
#include <type_traits>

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

    template <std::floating_point T>
    static constexpr T radToDegFactor = static_cast<T>(180.0) / std::numbers::pi_v<T>;

    template <std::floating_point T>
    static constexpr T degToRadFactor = static_cast<T>(1.0) / radToDegFactor<T>;

    template <std::floating_point T>
    T degreesToRadians(T toConvert) {
        assert(std::isfinite(toConvert));
        return toConvert * degToRadFactor<T>;
    }

    template <std::floating_point T>
    T radiansToDegrees(T toConvert) {
        assert(std::isfinite(toConvert));
        return toConvert * radToDegFactor<T>;
    }

    template <std::floating_point T>
    T lerp(T start, T end, T alpha) {
        assert(std::isfinite(start));
        assert(std::isfinite(end));
        assert(std::isfinite(alpha));
        return (end - start) * alpha + start;
    }

    template <std::floating_point T>
    T inverseLerp(T start, T end, T value) {
        assert(std::isfinite(start));
        assert(std::isfinite(end));
        assert(std::isfinite(value));
        assert(start != end);
        return (value - start) / (end - start);
    }

    template <std::floating_point T>
    T wrapAngleDegU(T angle) {
        assert(std::isfinite(angle));

        if (angle >= T{} && angle < T{ 360 }) return angle;

        angle = std::fmod(angle, T{ 360 });

        if (angle < T{}) angle += T{ 360 };

        return angle >= T{ 360 } ? T{} : angle;
    }

    template <std::floating_point T>
    T wrapAngleRadU(T angle) {
        assert(std::isfinite(angle));

        constexpr T twoPi = T{ 2 } * std::numbers::pi_v<T>;

        if (angle >= T{} && angle < twoPi) return angle;

        angle = std::fmod(angle, twoPi);

        if (angle < T{}) angle += twoPi;

        return angle >= twoPi ? T{} : angle;
    }

    template <std::floating_point T>
    T wrapAngleDeg(T angle) {
        assert(std::isfinite(angle));

        if (angle >= T{ -180 } && angle < T{ 180 }) return angle;

        angle = std::fmod(angle, T{ 360 });

        if (angle < T{ -180 }) angle += T{ 360 };
        else if (angle >= T{ 180 }) angle -= T{ 360 };

        return angle;
    }

    template <std::floating_point T>
    T wrapAngleRad(T angle) {
        assert(std::isfinite(angle));

        constexpr T pi = std::numbers::pi_v<T>;
        constexpr T twoPi = T{ 2 } * pi;

        if (angle >= -pi && angle < pi) return angle;

        angle = std::fmod(angle, twoPi);

        if (angle < -pi) angle += twoPi;
        else if (angle >= pi) angle -= twoPi;

        return angle;
    }

    template <std::floating_point T>
    T shortestAngleDifferenceDeg(T start, T target) {
        return wrapAngleDeg(target - start);
    }

    template <std::floating_point T>
    T shortestAngleDifferenceRad(T start, T target) {
        return wrapAngleRad(target - start);
    }

    template <std::floating_point T>
    T reRange (T oldStart, T oldEnd, T value, T newStart, T newEnd) {
        return lerp(newStart, newEnd, inverseLerp(oldStart, oldEnd, value));
    }

    template <std::floating_point T>
    constexpr T sign(T value) {
        return (T{} < value) - (value < T{});
    }

    template <std::floating_point T>
    constexpr T safeArcCos(T value) {
        assert(std::isfinite(value));
        value = std::clamp(value, T{ -1 }, T{ 1 });
        return std::acos(value);
    }

    template <std::floating_point T>
    constexpr T safeArcSin(T value) {
        assert(std::isfinite(value));
        value = std::clamp(value, T{ -1 }, T{ 1 });
        return std::asin(value);
    }

    template <std::integral T>
        requires (!std::same_as<T, bool>)
    constexpr std::string toHex(T toStringify) {
        constexpr char hexCharacters[] = "0123456789abcdef";

        using U = std::make_unsigned_t<T>;
        U value = static_cast<U>(toStringify);

        constexpr arrIdx numCharacters = sizeof(T) * 2 + 2; // +2 for 0x

        std::string toReturn(numCharacters, '0');
        toReturn[1] = 'x';

        for (arrIdx pos = 2; pos < numCharacters; pos++) {
            toReturn[pos] = hexCharacters[(value >> ((numCharacters - pos - 1) * 4)) & 0xF];
        }

        return toReturn;
    }

    constexpr uint8 hexPairToByte(char a = '\0', char b = '\0') {
        uint8 toReturn = 0;

        if (a != '\0') {
            if (a >= '0' && a <= '9') toReturn |= ((a - '0') << 4);
            else if (a >= 'a' && a <= 'f') toReturn |= ((a - 'a' + 10) << 4);
            else if (a >= 'A' && a <= 'F') toReturn |= ((a - 'A' + 10) << 4);
        }
        if (b != '\0') {
            if (b >= '0' && b <= '9') toReturn |= (b - '0');
            else if (b >= 'a' && b <= 'f') toReturn |= (b - 'a' + 10);
            else if (b >= 'A' && b <= 'F') toReturn |= (b - 'A' + 10);
        }
        return toReturn;
    }

    template <std::floating_point T, typename Derived>
        requires std::floating_point<T>
    struct SFloat3 {
        T x{};
        T y{};
        T z{};
    private:
        friend Derived;

        Derived& derived() {
            return static_cast<Derived&>(*this);
        }

        const Derived& derived() const {
            return static_cast<const Derived&>(*this);
        }

        SFloat3() = default;

        SFloat3(T _x, T _y, T _z) : x(_x), y(_y), z(_z) {

        }

        SFloat3(T v) : x(v), y(v), z(v) {

        }
    public:
        Derived& operator+=(const Derived& other) {
            x += other.x;
            y += other.y;
            z += other.z;
            return derived();
        }

        Derived operator+(const Derived& other) const {
            Derived toReturn = derived();
            return toReturn += other;
        }

        Derived& operator+=(T v) {
            x += v;
            y += v;
            z += v;
            return derived();
        }

        Derived operator+(T v) const {
            Derived toReturn = derived();
            return toReturn += v;
        }

        Derived& operator*=(const Derived& other) {
            x *= other.x;
            y *= other.y;
            z *= other.z;
            return derived();
        }

        Derived operator*(const Derived& other) const {
            Derived toReturn = derived();
            return toReturn *= other;
        }

        Derived& operator*=(T v) {
            x *= v;
            y *= v;
            z *= v;
            return derived();
        }

        Derived operator*(T v) const {
            Derived toReturn = derived();
            toReturn *= v;
            return toReturn;
        }

        Derived& operator-=(const Derived& other) {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            return derived();
        }

        Derived operator-(const Derived& other) const {
            Derived toReturn = derived();
            toReturn -= other;
            return toReturn;
        }

        Derived& operator-=(T v) {
            x -= v;
            y -= v;
            z -= v;
            return derived();
        }

        Derived operator-(T v) const {
            Derived toReturn = derived();
            return toReturn -= v;
        }

        Derived& operator/=(const Derived& other) {
            x /= other.x;
            y /= other.y;
            z /= other.z;

            return derived();
        }

        Derived operator/(const Derived& other) const {
            Derived toReturn = derived();
            return toReturn /= other;
        }

        Derived& operator/=(T v) {
            x /= v;
            y /= v;
            z /= v;

            return derived();
        }

        Derived operator/(T v) const {
            Derived toReturn = derived();
            return toReturn /= v;
        }

        bool isNaN() const {
            return std::isnan(x) || std::isnan(y) || std::isnan(z);
        }

        bool isINF() const {
            return std::isinf(x) || std::isinf(y) || std::isinf(z);
        }

        bool isReal() const{
            return !isNaN() && !isINF();
        }

        T magnitudeSquared() const {
            return x * x + y * y + z * z;
        }

        T magnitude() const {
            return std::sqrt(magnitudeSquared());
        }

        bool operator<(const Derived& other) const {
            return magnitudeSquared() < other.magnitudeSquared();
        }

        bool operator<=(const Derived& other) const {
            return magnitudeSquared() <= other.magnitudeSquared();
        }

        bool operator>(const Derived& other) const {
            return magnitudeSquared() > other.magnitudeSquared();
        }

        bool operator>=(const Derived& other) const {
            return magnitudeSquared() >= other.magnitudeSquared();
        }

        bool operator==(const Derived& other) const {
            return (x == other.x) && (y == other.y) && (z == other.z);
        }

        bool operator!=(const Derived& other) const {
            return !(derived() == other);
        }

        Derived& normalize() {
            T m = magnitude();
            if (m == T{}) return derived();
            x /= m;
            y /= m;
            z /= m;
            return derived();
        }

        Derived getNormalized() const {
            Derived toReturn = derived();
            return toReturn.normalize();
        }

        Derived operator-() const {
            Derived toReturn = derived();
            toReturn.x = -x;
            toReturn.y = -y;
            toReturn.z = -z;
            return toReturn;
        }

        T operator[](arrIdx idx) const {
            assert(idx < 3);

            switch (idx) {
            case 0: return x;
            case 1: return y;
            default: return z;
            }
        }

        T& operator[](arrIdx idx) {
            assert(idx < 3);

            switch (idx) {
            case 0: return x;
            case 1: return y;
            default: return z;
            }
        }

        bool isZero() const {
            return x == T{} && y == T{} && z == T{};
        }

        bool isNearlyZero(T epsilon = T(0.00001)) const {
            return std::abs(x) <= epsilon &&
                std::abs(y) <= epsilon &&
                std::abs(z) <= epsilon;
        }

        bool nearlyEquals(const SFloat3& other, T epsilon = T(0.00001)) const {
            return nearlyEqual(x, other.x, epsilon, epsilon) && nearlyEqual(y, other.y, epsilon, epsilon) && nearlyEqual(z, other.z, epsilon, epsilon);
        }

        bool isNormalized() const {
            return nearlyEqual(magnitudeSquared(), T{ 1 });
        }

        T dot(const SFloat3& other) const {
            return x * other.x + y * other.y + z * other.z;
        }

        static Derived lerp(const Derived& start, const Derived& end, T alpha) {
            Derived toReturn = start;
            return toReturn.lerp(end, alpha);
        }

        Derived& lerp(T end, T alpha) {
            x = Core::Math::lerp(x, end, alpha);
            y = Core::Math::lerp(y, end, alpha);
            z = Core::Math::lerp(z, end, alpha);
            return derived();
        }

        Derived& lerp(const Derived& end, T alpha) {
            x = Core::Math::lerp(x, end.x, alpha);
            y = Core::Math::lerp(y, end.y, alpha);
            z = Core::Math::lerp(z, end.z, alpha);
            return derived();
        }

        Derived getLerped(T end, T alpha) const {
            Derived toReturn = derived();
            return toReturn.lerp(end, alpha);
        }

        Derived getLerped(const Derived& end, T alpha) const {
            Derived toReturn = derived();
            return toReturn.lerp(end, alpha);
        }

        static Derived clamp(const Derived& toClamp, T min, T max) {
            Derived toReturn = toClamp;
            return toReturn.clamp(min, max);
        }

        Derived& clamp(T min, T max) {
            assert(min <= max);
            x = std::clamp(x, min, max);
            y = std::clamp(y, min, max);
            z = std::clamp(z, min, max);
            return derived();
        }

        Derived getClamped(T min, T max) const {
            Derived toReturn = derived();
            return toReturn.clamp(min, max);
        }

        Derived& abs() {
            x = std::abs(x);
            y = std::abs(y);
            z = std::abs(z);
            return derived();
        }

        Derived getAbs() const {
            Derived toReturn = derived();
            return toReturn.abs();
        }

        T minComponent() const {
            return std::min(std::min(x, y), z);
        }

        T maxComponent() const {
            return std::max(std::max(x, y), z);
        }

        T sumComponents() const {
            return x + y + z;
        }

        T multComponents() const {
            return x * y * z;
        }

        T averageComponents() const {
            return sumComponents() / T{ 3 };
        }

        Derived componentwiseMin(const Derived& other) const {
            Derived toReturn = derived();
            toReturn.x = std::min(x, other.x);
            toReturn.y = std::min(y, other.y);
            toReturn.z = std::min(z, other.z);
            return toReturn;
        }

        Derived componentwiseMax(const Derived& other) const {
            Derived toReturn = derived();
            toReturn.x = std::max(x, other.x);
            toReturn.y = std::max(y, other.y);
            toReturn.z = std::max(z, other.z);
            return toReturn;
        }
    };

    template <std::floating_point T, typename Derived>
        requires std::floating_point<T>
    struct SFloat4 {
        T x{};
        T y{};
        T z{};
        T w{};

    private:
        friend Derived;

        Derived& derived() {
            return static_cast<Derived&>(*this);
        }

        const Derived& derived() const {
            return static_cast<const Derived&>(*this);
        }

        SFloat4() = default;

        SFloat4(T _x, T _y, T _z, T _w) : x(_x), y(_y), z(_z), w(_w) {

        }

        SFloat4(T v) : x(v), y(v), z(v), w(v) {

        }

    public:
        Derived& operator+=(const Derived& other) {
            x += other.x;
            y += other.y;
            z += other.z;
            w += other.w;
            return derived();
        }

        Derived operator+(const Derived& other) const {
            Derived toReturn = derived();
            return toReturn += other;
        }

        Derived& operator+=(T v) {
            x += v;
            y += v;
            z += v;
            w += v;
            return derived();
        }

        Derived operator+(T v) const {
            Derived toReturn = derived();
            return toReturn += v;
        }

        Derived& operator*=(const Derived& other) {
            x *= other.x;
            y *= other.y;
            z *= other.z;
            w *= other.w;
            return derived();
        }

        Derived operator*(const Derived& other) const {
            Derived toReturn = derived();
            return toReturn *= other;
        }

        Derived& operator*=(T v) {
            x *= v;
            y *= v;
            z *= v;
            w *= v;
            return derived();
        }

        Derived operator*(T v) const {
            Derived toReturn = derived();
            return toReturn *= v;
        }

        Derived& operator-=(const Derived& other) {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            w -= other.w;
            return derived();
        }

        Derived operator-(const Derived& other) const {
            Derived toReturn = derived();
            return toReturn -= other;
        }

        Derived& operator-=(T v) {
            x -= v;
            y -= v;
            z -= v;
            w -= v;
            return derived();
        }

        Derived operator-(T v) const {
            Derived toReturn = derived();
            return toReturn -= v;
        }

        Derived& operator/=(const Derived& other) {
            x /= other.x;
            y /= other.y;
            z /= other.z;
            w /= other.w;
            return derived();
        }

        Derived operator/(const Derived& other) const {
            Derived toReturn = derived();
            return toReturn /= other;
        }

        Derived& operator/=(T v) {
            x /= v;
            y /= v;
            z /= v;
            w /= v;
            return derived();
        }

        Derived operator/(T v) const {
            Derived toReturn = derived();
            return toReturn /= v;
        }

        bool isNaN() const {
            return std::isnan(x) || std::isnan(y) ||
                std::isnan(z) ||
                std::isnan(w);
        }

        bool isINF() const {
            return std::isinf(x) ||
                std::isinf(y) ||
                std::isinf(z) ||
                std::isinf(w);
        }

        bool isReal() const {
            return !isNaN() && !isINF();
        }

        T magnitudeSquared() const {
            return x * x + y * y + z * z + w * w;
        }

        T magnitude() const {
            return std::sqrt(magnitudeSquared());
        }

        bool operator<(const Derived& other) const {
            return magnitudeSquared() < other.magnitudeSquared();
        }

        bool operator<=(const Derived& other) const {
            return magnitudeSquared() <= other.magnitudeSquared();
        }

        bool operator>(const Derived& other) const {
            return magnitudeSquared() > other.magnitudeSquared();
        }

        bool operator>=(const Derived& other) const {
            return magnitudeSquared() >= other.magnitudeSquared();
        }

        bool operator==(const Derived& other) const {
            return (x == other.x) &&
                (y == other.y) &&
                (z == other.z) &&
                (w == other.w);
        }

        bool operator!=(const Derived& other) const {
            return !(derived() == other);
        }

        Derived& normalize() {
            T m = magnitude();
            if (m == T{}) return derived();
            x /= m;
            y /= m;
            z /= m;
            w /= m;
            return derived();
        }

        Derived getNormalized() const {
            Derived toReturn = derived();
            return toReturn.normalize();
        }

        Derived operator-() const {
            Derived toReturn = derived();
            toReturn.x = -x;
            toReturn.y = -y;
            toReturn.z = -z;
            toReturn.w = -w;
            return toReturn;
        }

        T operator[](arrIdx idx) const {
            assert(idx < 4);

            switch (idx) {
            case 0: return x;
            case 1: return y;
            case 2: return z;
            default: return w;
            }
        }

        T& operator[](arrIdx idx) {
            assert(idx < 4);

            switch (idx) {
            case 0: return x;
            case 1: return y;
            case 2: return z;
            default: return w;
            }
        }

        bool isZero() const {
            return x == T{} && y == T{} && z == T{} && w == T{};
        }

        bool isNearlyZero(T epsilon = T(0.00001)) const {
            return std::abs(x) <= epsilon &&
                std::abs(y) <= epsilon &&
                std::abs(z) <= epsilon &&
                std::abs(w) <= epsilon;
        }

        bool nearlyEquals(const SFloat4& other, T epsilon = T(0.00001)) const {
            return nearlyEqual(x, other.x, epsilon, epsilon) && nearlyEqual(y, other.y, epsilon, epsilon) && nearlyEqual(z, other.z, epsilon, epsilon) && nearlyEqual(w, other.w, epsilon, epsilon);
        }

        bool isNormalized() const {
            return nearlyEqual(magnitudeSquared(), T{ 1 });
        }

        T dot(const SFloat4& other) const {
            return x * other.x + y * other.y + z * other.z + w * other.w;
        }

        static Derived lerp(const Derived& start, const Derived& end, T alpha) {
            Derived toReturn = start;
            return toReturn.lerp(end, alpha);
        }

        Derived& lerp(T end, T alpha) {
            x = Core::Math::lerp(x, end, alpha);
            y = Core::Math::lerp(y, end, alpha);
            z = Core::Math::lerp(z, end, alpha);
            w = Core::Math::lerp(w, end, alpha);
            return derived();
        }

        Derived& lerp(const Derived& end, T alpha) {
            x = Core::Math::lerp(x, end.x, alpha);
            y = Core::Math::lerp(y, end.y, alpha);
            z = Core::Math::lerp(z, end.z, alpha);
            w = Core::Math::lerp(w, end.w, alpha);
            return derived();
        }

        Derived getLerped(T end, T alpha) const {
            Derived toReturn = derived();
            return toReturn.lerp(end, alpha);
        }

        Derived getLerped(const Derived& end, T alpha) const {
            Derived toReturn = derived();
            return toReturn.lerp(end, alpha);
        }

        static Derived clamp(const Derived& toClamp, T min, T max) {
            Derived toReturn = toClamp;
            return toReturn.clamp(min, max);
        }

        Derived& clamp(T min, T max) {
            assert(min <= max);
            x = std::clamp(x, min, max);
            y = std::clamp(y, min, max);
            z = std::clamp(z, min, max);
            w = std::clamp(w, min, max);
            return derived();
        }

        Derived getClamped(T min, T max) const {
            Derived toReturn = derived();
            return toReturn.clamp(min, max);
        }

        Derived& abs() {
            x = std::abs(x);
            y = std::abs(y);
            z = std::abs(z);
            w = std::abs(w);
            return derived();
        }

        Derived getAbs() const {
            Derived toReturn = derived();
            return toReturn.abs();
        }

        T minComponent() const {
            return std::min(std::min(x, y), std::min(z, w));
        }

        T maxComponent() const {
            return std::max(std::max(x, y), std::max(z, w));
        }

        T sumComponents() const {
            return x + y + z + w;
        }

        T multComponents() const {
            return x * y * z * w;
        }

        T averageComponents() const {
            return sumComponents() / T{ 4 };
        }

        Derived componentwiseMin(const Derived& other) const {
            Derived toReturn = derived();
            toReturn.x = std::min(x, other.x);
            toReturn.y = std::min(y, other.y);
            toReturn.z = std::min(z, other.z);
            toReturn.w = std::min(w, other.w);
            return toReturn;
        }

        Derived componentwiseMax(const Derived& other) const {
            Derived toReturn = derived();
            toReturn.x = std::max(x, other.x);
            toReturn.y = std::max(y, other.y);
            toReturn.z = std::max(z, other.z);
            toReturn.w = std::max(w, other.w);
            return toReturn;
        }
    };

    template <std::floating_point T>
    struct SVector3T : public SFloat3<T, SVector3T<T>> {
        using Base = SFloat3<T, SVector3T<T>>;
        using Base::x;
        using Base::y;
        using Base::z;

        SVector3T() = default;

        SVector3T(T x, T y, T z) : Base(x, y, z) {}

        SVector3T(T v) : Base(v) {}

        SVector3T& cross(const SVector3T& other) {
            T newX = y * other.z - z * other.y;
            T newY = z * other.x - x * other.z;
            T newZ = x * other.y - y * other.x;
            
            x = newX;
            y = newY;
            z = newZ;

            return *this;
        }

        SVector3T getCrossed(const SVector3T& other) const {
            SVector3T toReturn = *this;
            return toReturn.cross(other);
        }

        static T distanceSquared(const SVector3T& a, const SVector3T& b) {
            T dx = b.x - a.x;
            T dy = b.y - a.y;
            T dz = b.z - a.z;
            return dx * dx + dy * dy + dz * dz;
        }

        T distanceSquared(const SVector3T& other) const {
            return distanceSquared(*this, other);
        }

        static T distance(const SVector3T& a, const SVector3T& b) {
            return std::sqrt(distanceSquared(a, b));
        }

        T distance(const SVector3T& other) const {
            return std::sqrt(distanceSquared(*this, other));
        }

        static SVector3T directionTo(const SVector3T& start, const SVector3T& target) {
            return (target - start).getNormalized();
        }

        SVector3T directionTo(const SVector3T& target) const {
            return directionTo(*this, target);
        }

        static T angleBetween(const SVector3T& a, const SVector3T& b) {
            T denominator = std::sqrt(a.magnitudeSquared() * b.magnitudeSquared());

            assert(denominator > T{});

            return safeArcCos(a.dot(b) / denominator);
        }

        T angleBetween(const SVector3T& other) const {
            return angleBetween(*this, other);
        }

        static SVector3T projectOnToVector(const SVector3T& toProject, const SVector3T& target) {
            T magnitudeSquared = target.magnitudeSquared();

            assert(magnitudeSquared > T{});

            return target * (toProject.dot(target) / magnitudeSquared);
        }
        
        SVector3T projectOnToVector(const SVector3T& target) const {
            return projectOnToVector(*this, target);
        }
        
        static SVector3T projectOnToPlane(const SVector3T& toProject, const SVector3T& planeNormal) {
            return toProject - projectOnToVector(toProject, planeNormal);
        }

        SVector3T projectOnToPlane(const SVector3T& planeNormal) const {
            return projectOnToPlane(*this, planeNormal);
        }

        static SVector3T reflect(const SVector3T& toProject, const SVector3T& planeNormal) {
            return toProject - projectOnToVector(toProject, planeNormal) * T { 2 };
        }

        SVector3T reflect(const SVector3T& planeNormal) const {
            return reflect(*this, planeNormal);
        }

        SVector3T& clampMagnitude(T min, T max) {
            assert(min >= T{});
            assert(min <= max);

            T current = Base::magnitude();

            if (current == T{})
                return *this;

            T factor = std::clamp(current, min, max) / current;

            *this *= factor;
            return *this;
        }

        SVector3T getClampedMagnitude(T min, T max) const {
            SVector3T toReturn = *this;
            return toReturn.clampMagnitude(min, max);
        }

        static bool isPerpendicular(const SVector3T& a, const SVector3T& b) {
            if (a.isZero() || b.isZero())
                return false;
            static constexpr T epsilon = T{ 0.00001 };
            static constexpr T epsilonSquared = epsilon * epsilon;
            T dotProduct = a.dot(b);
            return dotProduct * dotProduct <= epsilonSquared * a.magnitudeSquared() * b.magnitudeSquared();
        }

        bool isPerpendicular(const SVector3T& other) const {
            return isPerpendicular(*this, other);
        }

        static bool isParallel(const SVector3T& a, const SVector3T& b) {
            if (a.isZero() || b.isZero())
                return false;
            static constexpr T epsilon = T{ 0.00001 };
            static constexpr T epsilonSquared = epsilon * epsilon;
            return a.getCrossed(b).magnitudeSquared() <= epsilonSquared * a.magnitudeSquared() * b.magnitudeSquared();
        }

        bool isParallel(const SVector3T& other) const {
            return isParallel(*this, other);
        }
        
        SVector3T getOrthogonal() const {
            T ax = std::abs(x);
            T ay = std::abs(y);
            T az = std::abs(z);

            if (ax < ay) {
                if (ax < az) {
                    return SVector3T(0, z, -y);
                }
                else {
                    return SVector3T(y, -x, 0);
                }
            }
            else {
                if (ay < az) {
                    return SVector3T(-z, 0, x);
                }
                return SVector3T(y, -x, 0);
            }
        }

        static const SVector3T forwardVector;
        static const SVector3T rightVector;
        static const SVector3T upVector;
    };

    template <std::floating_point T>
    inline const SVector3T<T> SVector3T<T>::forwardVector{ 1, 0, 0 };

    template <std::floating_point T>
    inline const SVector3T<T> SVector3T<T>::rightVector{ 0, 1, 0 };

    template <std::floating_point T>
    inline const SVector3T<T> SVector3T<T>::upVector{ 0, 0, 1 };

    using SVector3D = SVector3T<double>;
    using SVector3F = SVector3T<float>;

    template <std::floating_point T>
    struct SVector4T : public SFloat4<T, SVector4T<T>> {
        using Base = SFloat4<T, SVector4T<T>>;
        using Base::x;
        using Base::y;
        using Base::z;
        using Base::w;

        SVector4T() = default;

        SVector4T(T x, T y, T z, T w) : Base(x, y, z, w) {}

        SVector4T(T v) : Base(v) {}

        SVector4T(const SVector3T<T>& other, T w)
            : Base(other.x, other.y, other.z, w) {
        }

        SVector3T<T> getXYZ() const {
            return SVector3T<T>(x, y, z);
        }

        static SVector4T fromPosition(const SVector3T<T>& pos) {
            return SVector4T(pos, T{ 1 });
        }

        static SVector4T fromDirection(const SVector3T<T>& direction) {
            return SVector4T(direction, T{});
        }

        SVector4T& perspectiveDivide() {
            assert(std::isfinite(w) && w != T{});
            return *this /= w;
        }

        SVector4T getPerspectiveDivided() const {
            SVector4T toReturn = *this;
            return toReturn.perspectiveDivide();
        }
    };

    using SVector4D = SVector4T<double>;
    using SVector4F = SVector4T<float>;

    template <std::floating_point T>
    struct SScale3T : public SFloat3<T, SScale3T<T>> {
        using Base = SFloat3<T, SScale3T<T>>;
        using Base::x;
        using Base::y;
        using Base::z;

        SScale3T() : Base(T{ 1 }) {}

        SScale3T(T x, T y, T z) : Base(x, y, z) {}

        SScale3T(T v) : Base(v) {}

        SScale3T& normalize() = delete;
        SScale3T getNormalized() const = delete;

        T magnitude() const = delete;
        T magnitudeSquared() const = delete;

        bool operator<(const SScale3T& other) const = delete;

        bool operator<=(const SScale3T& other) const = delete;

        bool operator>(const SScale3T& other) const = delete;

        bool operator>=(const SScale3T& other) const = delete;

        bool isNormalized() const = delete;

        bool isIdentity() const {
            return x == T{ 1 } && y == T{ 1 } && z == T{ 1 };
        }

        bool isNearlyIdentity() const {
            return nearlyEqual(x, T{ 1 }) && nearlyEqual(y, T{ 1 }) && nearlyEqual(z, T{ 1 });
        }

        bool isUniform() const {
            return x == y && y == z;
        }

        bool isInvertible() const {
            return Base::isReal() && x != T{} && y != T{} && z != T{};
        }

        SScale3T& inverse() {
            assert(isInvertible());

            x = T{ 1 } / x;
            y = T{ 1 } / y;
            z = T{ 1 } / z;

            return *this;
        }

        SScale3T getInversed() const {
            SScale3T toReturn = *this;
            return toReturn.inverse();
        }

        bool hasNegativeScale() const{
            return x < T{} || y < T{} || z < T{};
        }

        bool isMirrored() const {
            if (!isInvertible()) return false;

            return (x < T{}) ^ (y < T{}) ^ (z < T{});
        }

        SVector3T<T> scaleVector(const SVector3T<T>& vector) const {
            return SVector3T<T>(
                x * vector.x,
                y * vector.y,
                z * vector.z
            );
        }

        T determinant() const {
            return Base::multComponents();
        }
    };

    using SScale3D = SScale3T<double>;
    using SScale3F = SScale3T<float>;


    template <std::floating_point T>
    struct SRotation3T {
    private:
        SVector3T<T> data;

        SRotation3T& wrapAngles() {
            data.x = wrapAngleRad(data.x);
            data.y = wrapAngleRad(data.y);
            data.z = wrapAngleRad(data.z);
            return *this;
        }
    public:

        SRotation3T() = default;

        SRotation3T(T roll, T pitch, T yaw) : data(roll, pitch, yaw) {
            wrapAngles();
        }

        SRotation3T(T v) : data(v) {
            wrapAngles();
        }

        static SRotation3T fromDegrees(T _x, T _y, T _z) {
            return SRotation3T(
                degreesToRadians(_x),
                degreesToRadians(_y),
                degreesToRadians(_z)
            );
        }

        static SRotation3T fromDegrees(T v) {
            return fromDegrees(v, v, v);
        }

        T roll() const { return data.x; };
        T pitch() const { return data.y; };
        T yaw() const { return data.z; };

        void setRoll(T v) { data.x = wrapAngleRad(v); };
        void setPitch(T v) { data.y = wrapAngleRad(v); };
        void setYaw(T v) { data.z = wrapAngleRad(v); };

        void addRoll(T v) { setRoll(data.x + v); };
        void addPitch(T v) { setPitch(data.y + v); };
        void addYaw(T v) { setYaw(data.z + v); };

        SVector3T<T> getDegrees() const {
            return SVector3T<T>(radiansToDegrees(data.x), radiansToDegrees(data.y), radiansToDegrees(data.z));
        }

        SVector3T<T> getRadians() const {
            return data;
        }

        bool isZero() const {
            return data.isZero();
        }

        bool isNearlyZero() const {
            return data.isNearlyZero();
        }

        bool isNaN() const {
            return data.isNaN();
        }

        bool isINF() const {
            return data.isINF();
        }

        bool isReal() const {
            return data.isReal();
        }

        bool operator==(const SRotation3T& other) const {
            return data == other.data;
        }

        bool operator!=(const SRotation3T& other) const {
            return data != other.data;
        }

        static SRotation3T shortestAngleDifference(const SRotation3T& a, const SRotation3T& b) {
            SRotation3T toReturn;
            toReturn.data.x = shortestAngleDifferenceRad(a.roll(), b.roll());
            toReturn.data.y = shortestAngleDifferenceRad(a.pitch(), b.pitch());
            toReturn.data.z = shortestAngleDifferenceRad(a.yaw(), b.yaw());
            return toReturn;
        }

        SRotation3T shortestAngleDifference(const SRotation3T& other) const {
            return shortestAngleDifference(*this, other);
        }

        bool nearlyEquals(const SRotation3T& other) const {
            return shortestAngleDifference(other).isNearlyZero();
        }

        SRotation3T& operator+=(const SRotation3T& other) {
            data += other.data;
            return wrapAngles();
        }

        SRotation3T operator+(const SRotation3T& other) const {
            SRotation3T toReturn = *this;
            return toReturn += other;
        }

        SRotation3T& operator-=(const SRotation3T& other) {
            data -= other.data;
            return wrapAngles();
        }

        SRotation3T operator-(const SRotation3T& other) const {
            SRotation3T toReturn = *this;
            return toReturn -= other;
        }

        static SRotation3T lerpFromDelta(const SRotation3T& start, const SRotation3T& delta, T alpha) {
            return SRotation3T(
                start.roll() + delta.roll() * alpha,
                start.pitch() + delta.pitch() * alpha,
                start.yaw() + delta.yaw() * alpha
            );
        }
    };

    using SRotation3D = SRotation3T<double>;
    using SRotation3F = SRotation3T<float>;

    template <std::floating_point T>
    struct SQuat { 
        /*
            sin^2(theta / 2) + cos^2(theta / 2) = 1
            sin^2(theta / 2) = x^2 + y^2 + z^2
            cos^2(theta / 2) = w^2
            x^2 + y^2 + z^2 + w^2 = 1
            axis = { a, b, c }
            s = sin(theta / 2)
            x = axis.a * s
            y = axis.b * s
            z = axis.c * s
            w = cos(theta / 2)
        */
    private:
        using dataType = SVector4T<T>;
        dataType data{ T{}, T{}, T{}, (T)1.0f };

        SQuat& multiplyInPlace(const SQuat& other) {
            T x = data.w * other.data.x + data.x * other.data.w + data.y * other.data.z - data.z * other.data.y;
            T y = data.w * other.data.y - data.x * other.data.z + data.y * other.data.w + data.z * other.data.x;
            T z = data.w * other.data.z + data.x * other.data.y - data.y * other.data.x + data.z * other.data.w;
            T w = data.w * other.data.w - data.x * other.data.x - data.y * other.data.y - data.z * other.data.z;

            data = dataType(x, y, z, w);
            return *this;
        }

        SQuat multiply(const SQuat& other) const {
            SQuat toReturn = *this;
            return toReturn.multiplyInPlace(other);
        }

        static SQuat makeFromSFloat3(const SVector3T<T>& other) {
            SQuat toReturn;
            toReturn.data = dataType(other, T{});
            return toReturn;
        }

        SQuat& safeNormalize() {
            if (!data.isReal()) {
                data = SVector4T<T>(T{}, T{}, T{}, T{ 1 });
                return *this;
            }

            const T maxComponent = std::max(std::max(std::abs(data.x), std::abs(data.y)), std::max(std::abs(data.z), std::abs(data.w)));

            if (maxComponent == T{}) {
                data = SVector4T<T>(T{}, T{}, T{}, T{ 1 });
                return *this;
            }

            data /= maxComponent;
            data /= data.magnitude();

            return *this;
        }
    public:
        SVector4T<T> getData() const {
            return data;
        }

        SQuat() = default;

        SQuat(const SVector3T<T>& axis, T angleDeg) {
            if (!axis.isReal() || !std::isfinite(angleDeg)) return;

            T maxComponent = axis.getAbs().maxComponent();

            if (maxComponent == T{}) return;

            SVector3T<T> normalizedAxis = axis / maxComponent;
            normalizedAxis.normalize();
            if (!normalizedAxis.isReal() || normalizedAxis.magnitude() == T{} || !std::isfinite(angleDeg)) return;

            T halfAngleRad = angleDeg * (std::numbers::pi_v<T> / (T)360.0f);

            T sHalf = std::sin(halfAngleRad);
            T cHalf = std::cos(halfAngleRad);

            data = dataType(
                normalizedAxis.x * sHalf,
                normalizedAxis.y * sHalf,
                normalizedAxis.z * sHalf,
                cHalf
            );
        }

        SQuat(const SRotation3T<T>& rot) {
            T sx = std::sin(rot.roll() / T{ 2 });
            T sy = std::sin(rot.pitch() / T{ 2 });
            T sz = std::sin(rot.yaw() / T{ 2 });

            T cx = std::cos(rot.roll() / T{ 2 });
            T cy = std::cos(rot.pitch() / T{ 2 });
            T cz = std::cos(rot.yaw() / T{ 2 });

            data = dataType(
                sx * cy * cz - cx * sy * sz,
                cx * sy * cz + sx * cy * sz,
                cx * cy * sz - sx * sy * cz,
                cx * cy * cz + sx * sy * sz
            );

            safeNormalize();
        }

        SQuat(T x, T y, T z, T w) : data(x, y, z, w) {
            safeNormalize();
        }

        explicit SQuat(const dataType& other) : data{ other } {
            safeNormalize();
        }

        SQuat& normalize() {
            data.normalize();
            return *this;
        }

        SQuat getNormalized() const {
            SQuat toReturn = *this;
            return toReturn.normalize();
        }
        
        SQuat& conjugate() {
            data.x = -data.x;
            data.y = -data.y;
            data.z = -data.z;
            return *this;
        }

        SQuat getConjugated() const {
            SQuat toReturn = *this;
            return toReturn.conjugate();
        }

        SQuat& inverse() {
            return conjugate();
        }

        SQuat getInversed() const {
            SQuat toReturn = *this;
            return toReturn.inverse();
        }

        SQuat& operator*=(const SQuat& other) {
            multiplyInPlace(other);
            return normalize();
        }

        SQuat operator*(const SQuat& other) const {
            SQuat toReturn = *this;
            return toReturn *= other;
        }

        SQuat operator-() const {
            SQuat toReturn = *this;
            toReturn.data = -toReturn.data;
            return toReturn;
        }

        SVector3T<T> getRotatedVector(const SVector3T<T>& other) const {
            SVector3T<T> toReturn = other;
            return rotateVector(toReturn);
        }

        SVector3T<T>& rotateVector(SVector3T<T>& other) const {
            SQuat rotated = multiply(makeFromSFloat3(other)).multiply(getInversed());
            
            other.x = rotated.data.x;
            other.y = rotated.data.y;
            other.z = rotated.data.z;
            
            return other;
        }

        bool isNaN() const {
            return data.isNaN();
        }

        bool isINF() const {
            return data.isINF();
        }

        bool isReal() const {
            return data.isReal();
        }

        bool isNormalized() const {
            return data.isNormalized();
        }

        T dot(const SQuat& other) const {
            return data.dot(other.data);
        }

        bool operator==(const SQuat& other) const {
            return data == other.data;
        }

        bool operator!=(const SQuat& other) const {
            return data != other.data;
        }

        bool nearlyEquals(const SQuat& other) const {
            return data.nearlyEquals(other.data);
        }

        bool isIdentity() const {
            return data.x == T{} &&
                data.y == T{} &&
                data.z == T{} &&
                std::abs(data.w) == T{ 1 };
        }

        bool isNearlyIdentity() const {
            return floatingPointEqual(data.x, T{}) &&
                floatingPointEqual(data.y, T{}) &&
                floatingPointEqual(data.z, T{}) &&
                floatingPointEqual(std::abs(data.w), T{ 1 });
        }

        bool isSameRotation(const SQuat& other, T epsilon = static_cast<T>(0.00001)) const {
            T distanceSquared;

            if (dot(other) < T{}) {
                distanceSquared = (data + other.data).magnitudeSquared();
            }
            else {
                distanceSquared = (data - other.data).magnitudeSquared();
            }

            return distanceSquared <= epsilon * epsilon;
        }

        T getHalfAngle() const {
            return std::atan2(data.getXYZ().magnitude(), data.w);
        }

        T getAngle() const {
            return 2 * getHalfAngle();
        }

        SVector3T<T> getAxis() const {
            return data.getXYZ().getNormalized();
        }

        SRotation3T<T> toEuler() const {
            T x = data.x;
            T y = data.y;
            T z = data.z;
            T w = data.w;

            T sinPitch = T{ 2 } * (w * y - z * x);

            constexpr T epsilon = std::numeric_limits<T>::epsilon() * T { 4 };
            constexpr T halfPi = std::numbers::pi_v<T> / T{ 2 };

            // Handle gimbal lock.
            if (std::abs(sinPitch) >= T{ 1 } - epsilon) {
                return SRotation3T<T>(
                    T{},
                    std::copysign(halfPi, sinPitch),
                    T{ 2 } * std::atan2(z, w)
                );
            }

            T roll = std::atan2(
                T{ 2 } * (w * x + y * z),
                T{ 1 } - T{ 2 } * (x * x + y * y)
            );

            T pitch = safeArcSin(sinPitch);

            T yaw = std::atan2(
                T{ 2 } * (w * z + x * y),
                T{ 1 } - T{ 2 } * (y * y + z * z)
            );

            return SRotation3T<T>(roll, pitch, yaw);
        }

        static SQuat relativeRotation(const SQuat& a, const SQuat& b) {
            T dot = a.dot(b);
            return dot < T{} ? -b * a.getInversed() : b * a.getInversed();
        }

        SQuat relativeRotation(const SQuat& other) const {
            return relativeRotation(*this, other);
        }

        static T angularDistance(const SQuat& a, const SQuat& b) {
            T difference = (a.data - b.data).magnitude();
            T sum = (a.data + b.data).magnitude();

            if (a.dot(b) < T{}) std::swap(difference, sum);

            return T{ 4 } * std::atan2(difference, sum);
        }

        T angularDistance(const SQuat& other) const {
            return angularDistance(*this, other);
        }

        SVector3T<T>& unrotateVector(SVector3T<T>& other) const {
            return getInversed().rotateVector(other);
        }

        SVector3T<T> getUnrotatedVector(const SVector3T<T>& other) const {
            SVector3T<T> toReturn = other;
            return unrotateVector(toReturn);
        }

        SVector3T<T> getForwardVector() const {
            return getRotatedVector(SVector3T<T>::forwardVector);
        }

        SVector3T<T> getRightVector() const {
            return getRotatedVector(SVector3T<T>::rightVector);
        }

        SVector3T<T> getUpVector() const {
            return getRotatedVector(SVector3T<T>::upVector);
        }

        static SQuat nlerp(const SQuat& start, const SQuat& end, T alpha) {
            dataType target = start.dot(end) < T{} ? -end.data : end.data;

            return SQuat(dataType::lerp(start.data, target, alpha));
        }

        static SQuat slerp(const SQuat& start, const SQuat& end, T alpha) {
            T dot = start.dot(end);
            dataType target = end.data;

            // Select the shortest path.
            if (dot < T{}) {
                target = -target;
                dot = -dot;
            }

            // Avoid division by a very small sine.
            if (dot > static_cast<T>(0.9995)) {
                return nlerp(start, end, alpha);
            }

            T theta = safeArcCos(dot);
            T sine = std::sin(theta);

            T startWeight = std::sin((T{ 1 } - alpha) * theta) / sine;

            T endWeight = std::sin(alpha * theta) / sine;

            return SQuat(start.data * startWeight + target * endWeight);
        }

        static SQuat rotateVectorTo(const SVector3T<T>& from, const SVector3T<T>& to) {
            SVector3T<T> a = from.getNormalized();
            SVector3T<T> b = to.getNormalized();

            if (a.isZero() || b.isZero()) {
                return SQuat();
            }

            T dot = a.dot(b);

            // Handle opposite or nearly opposite directions.
            if (dot <= T{ -1 } +
                std::numeric_limits<T>::epsilon() * T { 4 }) {

                SVector3T<T> axis = a.getOrthogonal().getNormalized();

                return SQuat(axis.x, axis.y, axis.z, T{});
            }

            SVector3T<T> axis = a.getCrossed(b);

            return SQuat(axis.x, axis.y, axis.z, T{ 1 } + dot);
        }
    };

    using SQuatD = SQuat<double>;
    using SQuatF = SQuat<float>;

    struct SRGB {
    private:
        SVector3F rgb;

        SRGB& normalize() {
            setRGB(rgb.x, rgb.y, rgb.z);
            return *this;
        };

    public:
        SRGB() = default;

        SRGB(float r, float g, float b) : rgb(r, g, b) {
            normalize();
        }

        SRGB(float v) : rgb(v) {
            normalize();
        }

        SRGB(const SVector3F& _rgb) : rgb(_rgb) {
            normalize();
        }

        float r() const { return rgb.x; };
        float g() const { return rgb.y; };
        float b() const { return rgb.z; };

        void setR(float v) { rgb.x = normalizeChannel(v); }
        void setG(float v) { rgb.y = normalizeChannel(v); }
        void setB(float v) { rgb.z = normalizeChannel(v); }

        SRGB& setRGB(float r, float g, float b) {
            setR(r);
            setG(g);
            setB(b);
            return *this;
        }
        
        static float normalizeChannel(float v) {
            if (std::isnan(v)) {
                return 0.0f;
            }

            return std::clamp(v, 0.0f, 1.0f);
        }

        SVector3F getRGB() const {
            return rgb;
        }

        SRGB& operator+=(const SRGB& other) {
            rgb += other.rgb;
            return normalize();
        }

        SRGB operator+(const SRGB& other) const {
            SRGB toReturn = *this;
            return toReturn += other;
        }

        SRGB& operator-=(const SRGB& other) {
            rgb -= other.rgb;
            return normalize();
        }

        SRGB operator-(const SRGB& other) const {
            SRGB toReturn = *this;
            return toReturn -= other;
        }

        SRGB& operator*=(const SRGB& other) {
            rgb *= other.rgb;
            return *this;
        }

        SRGB operator*(const SRGB& other) const {
            SRGB toReturn = *this;
            return toReturn *= other;
        }

        SRGB& operator+=(float v) {
            rgb += v;
            return normalize();
        }

        SRGB operator+(float v) const {
            SRGB toReturn = *this;
            return toReturn += v;
        }

        SRGB& operator-=(float v) {
            rgb -= v;
            return normalize();
        }

        SRGB operator-(float v) const {
            SRGB toReturn = *this;
            return toReturn -= v;
        }

        SRGB& operator*=(float v) {
            rgb *= v;
            return normalize();
        }

        SRGB operator*(float v) const {
            SRGB toReturn = *this;
            return toReturn *= v;
        }

        SRGB& operator/=(const SRGB& other) {
            rgb /= other.rgb;
            return normalize();
        }

        SRGB operator/(const SRGB& other) const {
            SRGB toReturn = *this;
            return toReturn /= other;
        }

        SRGB& operator/=(float v) {
            rgb /= v;
            return normalize();
        }

        SRGB operator/(float v) const {
            SRGB toReturn = *this;
            return toReturn /= v;
        }

        bool operator==(const SRGB& other) const {
            return rgb == other.rgb;
        }

        bool operator!=(const SRGB& other) const {
            return rgb != other.rgb;
        }

        static SRGB lerp(const SRGB& start, const SRGB& end, float alpha) {
            SRGB toReturn = start;
            toReturn.rgb.lerp(end.rgb, alpha);
            return toReturn.normalize();
        }

        SRGB lerp(const SRGB& end, float alpha) const {
            return lerp(*this, end, alpha);
        }

        bool nearlyEquals(const SRGB& other) const {
            return rgb.nearlyEquals(other.rgb);
        }

        float getLuminance() const {
            return rgb.dot(SVector3F(0.2126f, 0.7152f, 0.0722f));
        }

        SRGB& grayscale() {
            float luminance = getLuminance();
            return setRGB(luminance, luminance, luminance);
        }

        SRGB getGrayscaled() const {
            SRGB toReturn = *this;
            return toReturn.grayscale();
        }

        SRGB& invert() {
            rgb.x = 1 - rgb.x;
            rgb.y = 1 - rgb.y;
            rgb.z = 1 - rgb.z;
            return *this;
        }

        SRGB getInverted() const {
            SRGB toReturn = *this;
            return toReturn.invert();
        }

        static SRGB average(std::span<SRGB> toAvg) {
            if (toAvg.size() < 1) return SRGB();
            float newR = 0.0f;
            float newG = 0.0f;
            float newB = 0.0f;
            for (const SRGB& c : toAvg) {
                newR += c.r();
                newG += c.g();
                newB += c.b();
            }
            newR /= toAvg.size();
            newG /= toAvg.size();
            newB /= toAvg.size();

            return SRGB(newR, newG, newB);
        }
    };

    struct SRGBA {
    private:
        SRGB rgb{};
        float alpha{1};

        SRGBA& normalize() {
            alpha = SRGB::normalizeChannel(alpha);
            return *this;
        }
    public:

        SRGBA() = default;

        SRGBA(float x, float y, float z, float w) : rgb(x, y, z), alpha(w) { normalize(); }

        SRGBA(float v) : rgb(v), alpha(v) { normalize(); }

        SRGBA(const SRGB& rgb) : rgb(rgb) { }

        SRGBA(const SRGB& rgb, float a) : rgb(rgb), alpha(a) { normalize(); }

        SRGBA(const SVector4F rgba) : SRGBA(SRGB(rgba.getXYZ()), rgba.w) {}

        float r() const { return rgb.r(); };
        float g() const { return rgb.g(); };
        float b() const { return rgb.b(); };
        float a() const { return alpha; };

        SVector4F getRGBA() const {
            return SVector4F(rgb.getRGB(), alpha);
        }

        SRGB getRGB() const {
            return rgb;
        }

        void setR(float v) { rgb.setR(v); }
        void setG(float v) { rgb.setG(v); }
        void setB(float v) { rgb.setB(v); }
        void setA(float v) { alpha = SRGB::normalizeChannel(v); }

        SRGBA& setRGB(float r, float g, float b) {
            rgb.setRGB(r, g, b);
            return *this;
        }

        SRGBA& setRGB(const SRGB& _rgb) {
            rgb = _rgb;
            return *this;
        }

        SRGBA& setRGBA(float r, float g, float b, float a) {
            setRGB(r, g, b);
            setA(a);
            return *this;
        }

        SRGBA& setRGBA(const SRGB& _rgb, float a) {
            rgb = _rgb;
            setA(a);
            return *this;
        }

        SRGBA& setRGBA(const SVector4F rgba) {
            return setRGBA(rgba.x, rgba.y, rgba.z, rgba.w);
        }

        SRGBA& operator+=(const SRGBA& other) {
            rgb += other.rgb;
            alpha += other.alpha;
            alpha = SRGB::normalizeChannel(alpha);
            return *this;
        }

        SRGBA operator+(const SRGBA& other) const {
            SRGBA toReturn = *this;
            return toReturn += other;
        }

        SRGBA& operator-=(const SRGBA& other) {
            rgb -= other.rgb;
            alpha -= other.alpha;
            alpha = SRGB::normalizeChannel(alpha);
            return *this;
        }

        SRGBA operator-(const SRGBA& other) const {
            SRGBA toReturn = *this;
            return toReturn -= other;
        }

        SRGBA& operator+=(const SRGB& other) {
            rgb += other;
            return *this;
        }

        SRGBA operator+(const SRGB& other) const {
            SRGBA toReturn = *this;
            return toReturn += other;
        }

        SRGBA& operator-=(const SRGB& other) {
            rgb -= other;
            return *this;
        }

        SRGBA operator-(const SRGB& other) const {
            SRGBA toReturn = *this;
            return toReturn -= other;
        }

        SRGBA& operator+=(float v) {
            rgb += v;
            return *this;
        }

        SRGBA operator+(float v) const {
            SRGBA toReturn = *this;
            return toReturn += v;
        }

        SRGBA& operator-=(float v) {
            rgb -= v;
            return *this;
        }

        SRGBA operator-(float v) const {
            SRGBA toReturn = *this;
            return toReturn -= v;
        }

        SRGBA& operator*=(const SRGBA& other) {
            rgb *= other.rgb;
            alpha *= other.alpha;
            alpha = SRGB::normalizeChannel(alpha);
            return *this;
        }

        SRGBA operator*(const SRGBA& other) const {
            SRGBA toReturn = *this;
            return toReturn *= other;
        }

        SRGBA& operator/=(const SRGBA& other) {
            rgb /= other.rgb;
            alpha /= other.alpha;
            alpha = SRGB::normalizeChannel(alpha);
            return *this;
        }

        SRGBA operator/(const SRGBA& other) const {
            SRGBA toReturn = *this;
            return toReturn /= other;
        }

        SRGBA& operator*=(const SRGB& other) {
            rgb *= other;
            return *this;
        }

        SRGBA operator*(const SRGB& other) const {
            SRGBA toReturn = *this;
            return toReturn *= other;
        }

        SRGBA& operator/=(const SRGB& other) {
            rgb /= other;
            return *this;
        }

        SRGBA operator/(const SRGB& other) const {
            SRGBA toReturn = *this;
            return toReturn /= other;
        }

        SRGBA& operator*=(float v) {
            rgb *= v;
            return *this;
        }

        SRGBA operator*(float v) const {
            SRGBA toReturn = *this;
            return toReturn *= v;
        }

        SRGBA& operator/=(float v) {
            rgb /= v;
            return *this;
        }

        SRGBA operator/(float v) const {
            SRGBA toReturn = *this;
            return toReturn /= v;
        }

        bool operator==(const SRGBA& other) const {
            return rgb == other.rgb && alpha == other.alpha;
        }

        bool operator!= (const SRGBA& other) const {
            return !(*this == other);
        }

        bool nearlyEquals(const SRGBA& other) const {
            return rgb.nearlyEquals(other.rgb) && nearlyEqual(alpha, other.alpha);
        }

        static SRGBA lerp(const SRGBA& start, const SRGBA& end, float lerpAlpha) {
            SRGBA toReturn;
            toReturn.rgb = toReturn.rgb.lerp(start.rgb, end.rgb, lerpAlpha);
            toReturn.alpha = Core::Math::lerp(start.alpha, end.alpha, lerpAlpha);
            return toReturn.normalize();
        }

        SRGBA lerp(const SRGBA& end, float lerpAlpha) const {
            return lerp(*this, end, lerpAlpha);
        }

        float getLuminance() const {
            return rgb.getLuminance();
        }

        SRGBA& grayscale() {
            rgb.grayscale();
            return *this;
        }

        SRGBA getGrayscaled() const {
            SRGBA toReturn = *this;
            return toReturn.grayscale();
        }

        SRGBA& invert() {
            rgb.invert();
            return *this;
        }

        SRGBA getInverted() const {
            SRGBA toReturn = *this;
            return toReturn.invert();
        }

        bool isOpaque() const {
            return alpha == 1.0f;
        }

        bool isTransparent() const {
            return alpha == 0.0f;
        }

        SRGBA& preMultiplyAlpha() {
            rgb *= alpha;
            return *this;
        }

        SRGBA getPreMultipliedAlpha() const {
            SRGBA toReturn = *this;
            return toReturn.preMultiplyAlpha();
        }

        SRGBA& unpremultiplyAlpha() {
            if (alpha != 0.0f) {
                rgb /= alpha;
            }

            return *this;
        }

        SRGBA getUnpremultipliedAlpha() const {
            SRGBA toReturn = *this;
            return toReturn.unpremultiplyAlpha();
        }

        static SRGBA blendOver(const SRGBA& foreground, const SRGBA& background) {
            return foreground.getBlendedOver(background);
        }

        SRGBA& blendOver(const SRGBA& background) {
            float backgroundWeight = background.alpha * (1.0f - alpha);
            float resultAlpha = alpha + backgroundWeight;
            if (resultAlpha == 0.0f) {
                setRGBA(0.0f, 0.0f, 0.0f, 0.0f);
                return *this;
            }

            SRGB resultRGB = (rgb * alpha + background.rgb * backgroundWeight) / resultAlpha;
            setRGBA(resultRGB, resultAlpha);

            return *this;
        }

        SRGBA getBlendedOver(const SRGBA& background) const {
            SRGBA toReturn = *this;
            return toReturn.blendOver(background);
        }

        static SRGBA average(std::initializer_list<SRGBA> toAvg) {
            std::vector<SRGB> extracted(toAvg.size());
            for (const SRGBA& rgba : toAvg) extracted.push_back(rgba.rgb);
            return SRGBA(SRGB::average(extracted), 1.0f);
        }
    };

    namespace LinearColor {
        static const SRGBA White(1.0f, 1.0f, 1.0f, 1.0f);
        static const SRGBA Gray(0.5f, 0.5f, 0.5f, 1.0f);
        static const SRGBA Black(0.0f, 0.0f, 0.0f, 1.0f);
        static const SRGBA Transparent(0.0f, 0.0f, 0.0f, 0.0f);
        static const SRGBA Red(1.0f, 0.0f, 0.0f, 1.0f);
        static const SRGBA Green(0.0f, 1.0f, 0.0f, 1.0f);
        static const SRGBA Blue(0.0f, 0.0f, 1.0f, 1.0f);
        static const SRGBA Yellow(1.0f, 1.0f, 0.0f, 1.0f);
        static const SRGBA Purple(0.75f, 0.0f, 0.75f, 1.0f);
    }

    struct SsRGBA {
    private:
        static uint8 linearChannelToSRGBByteUnsafe(float value) {
            assert(value >= 0.0f && value <= 1.0f);

            float encoded = value <= 0.0031308f ? 12.92f * value : 1.055f * std::pow(value, 1.0f / 2.4f) - 0.055f;

            return static_cast<uint8>(std::round(encoded * 255.0f));
        }
    public:
        uint8 r{};
        uint8 g{};
        uint8 b{};
        uint8 a{ 255 };

        SsRGBA() = default;

        SsRGBA(uint8 r, uint8 g, uint8 b, uint8 a) : r(r), g(g), b(b), a(a) {}

        static uint8 linearChannelToSRGBByte(float value) {
            return linearChannelToSRGBByteUnsafe(SRGB::normalizeChannel(value));
        }

        SsRGBA(const SRGBA& toConvert) {
            r = linearChannelToSRGBByteUnsafe(toConvert.r());
            g = linearChannelToSRGBByteUnsafe(toConvert.g());
            b = linearChannelToSRGBByteUnsafe(toConvert.b());
            a = std::round(toConvert.a() * 255.0f);
        }

        SsRGBA(const SRGB& toConvert) : SsRGBA(SRGBA(toConvert)) {}

        static float sRGBByteToLinearChannel(uint8 value) {
            float normalized = (float)value / 255.0f;
            float decoded = normalized <= 0.04045f ? normalized / 12.92f : std::pow(((normalized + 0.055f) / 1.055f), 2.4f);
            return decoded;
        }

        SRGBA toLinear() const {
            return SRGBA(sRGBByteToLinearChannel(r), sRGBByteToLinearChannel(g), sRGBByteToLinearChannel(b), (float)a / 255.0f);
        }

        bool operator==(const SsRGBA& other) const {
            return r == other.r && g == other.g && b == other.b && a == other.a;
        }

        bool operator!=(const SsRGBA& other) const {
            return !(*this == other);
        }

        bool isOpaque() const {
            return a == 255;
        }

        bool isTransparent() const {
            return a == 0;
        }

        static uint32 pack(const SsRGBA& toPack) {
            return ((uint32)toPack.r << 24) | ((uint32)toPack.g << 16) | ((uint32)toPack.b << 8) | ((uint32)toPack.a);
        }

        uint32 pack() const {
            return pack(*this);
        }

        static SsRGBA unpack(uint32 toUnpack) {
            SsRGBA toReturn;

            toReturn.r = (toUnpack >> 24) & 0xFF;
            toReturn.g = (toUnpack >> 16) & 0xFF;
            toReturn.b = (toUnpack >> 8) & 0xFF;
            toReturn.a = toUnpack & 0xFF;

            return toReturn;
        }

        static std::string toHex(const SsRGBA& toStringify) {
            return Core::Math::toHex(toStringify.pack());
        }

        static SsRGBA fromHex(std::string_view toParse) {
            if (toParse.starts_with("0x") || toParse.starts_with("0X")) {
                toParse.remove_prefix(2);
            }

            if (toParse.length() != 6 && toParse.length() != 8) {
                return SsRGBA::unpack(0xdeaddead);
            }

            if (toParse.find_first_not_of("0123456789abcdefABCDEF") != std::string_view::npos) {
                return SsRGBA::unpack(0xdeaddead);
            }

            SsRGBA toReturn;

            toReturn.r = hexPairToByte(toParse[0], toParse[1]);
            toReturn.g = hexPairToByte(toParse[2], toParse[3]);
            toReturn.b = hexPairToByte(toParse[4], toParse[5]);

            if (toParse.length() == 8) {
                toReturn.a = hexPairToByte(toParse[6], toParse[7]);
            }

            return toReturn;
        }
    };

    template<std::floating_point T>
    struct STransformationT {
        SVector3T<T> position{};
        SQuat<T> rotation{};
        SScale3T<T> scale{};

        STransformationT() = default;

        STransformationT(SVector3T<T> position) : position(position) {};
        STransformationT(SVector3T<T> position, SRotation3T<T> rotation, SScale3T<T> scale) : position(position), rotation(rotation), scale(scale) {};
        STransformationT(SVector3T<T> position, SQuat<T> rotation, SScale3T<T> scale) : position(position), rotation(rotation), scale(scale) {};

        bool isIdentity() const {
            return position.isZero() && rotation.isIdentity() && scale.isIdentity();
        }

        bool isNearlyIdentity() const {
            return position.isNearlyZero() && rotation.isNearlyIdentity() && scale.isNearlyIdentity();
        }

        bool isReal() const {
            return position.isReal() && rotation.isReal() && scale.isReal();
        }

        bool isInvertible() const {
            return isReal() && scale.isInvertible();
        }

        bool operator==(const STransformationT& other) const {
            return position == other.position && rotation == other.rotation && scale == other.scale;
        }

        bool operator!=(const STransformationT& other) const {
            return !(*this == other);
        }

        static bool nearlyEquals(const STransformationT& a, const STransformationT& b) {
            return a.position.nearlyEquals(b.position) && a.rotation.isSameRotation(b.rotation) && a.scale.nearlyEquals(b.scale);
        }

        bool nearlyEquals(const STransformationT& other) const {
            return nearlyEquals(*this, other);
        }

        SVector3T<T> relativeToWorldVector(const SVector3T<T>& relative) const {
            return rotation.getRotatedVector(scale.scaleVector(relative));
        }

        SVector3T<T> worldToRelativeVector(const SVector3T<T>& world) const {
            return scale.getInversed().scaleVector(rotation.getUnrotatedVector(world));
        }

        SVector3T<T> relativeToWorldLocation(const SVector3T<T>& relative) const {
            return relativeToWorldVector(relative) + position;
        }

        SVector3T<T> worldToRelativeLocation(const SVector3T<T>& world) const {
            return worldToRelativeVector(world - position);
        }

        SVector3T<T> relativeToWorldDirection(const SVector3T<T>& direction) const {
            return rotation.getRotatedVector(direction);
        }

        SVector3T<T> worldToRelativeDirection(const SVector3T<T>& direction) const {
            return rotation.getUnrotatedVector(direction);
        }

        SQuat<T> relativeToWorldRotation(const SQuat<T>& relative) const {
            return rotation * relative;
        }

        SQuat<T> worldToRelativeRotation(const SQuat<T>& world) const {
            return rotation.getInversed() * world;
        }

        STransformationT relativeToWorldTransform(const STransformationT& relative) const {
            return STransformationT(relativeToWorldLocation(relative.position), relativeToWorldRotation(relative.rotation), scale * relative.scale);
        }

        STransformationT worldToRelativeTransform(const STransformationT& world) const {
            return STransformationT(worldToRelativeLocation(world.position), worldToRelativeRotation(world.rotation), world.scale / scale);
        }

        static STransformationT relativeToRelativeTransform(const STransformationT& relative, const STransformationT& sourceSpace, const STransformationT& targetSpace) {
            return targetSpace.worldToRelativeTransform(sourceSpace.relativeToWorldTransform(relative));
        }

        STransformationT relativeToRelativeTransform(const STransformationT& sourceSpace, const STransformationT& targetSpace) const {
            return relativeToRelativeTransform(*this, sourceSpace, targetSpace);
        }

        STransformationT& translate(const SVector3T<T>& translation) {
            position += translation;
            return *this;
        }

        STransformationT getTranslated(const SVector3T<T>& translation) const {
            STransformationT toReturn = *this;
            return toReturn.translate(translation);
        }

        STransformationT& translateLocally(const SVector3T<T>& translation) {
            position += rotation.getRotatedVector(translation);
            return *this;
        }

        STransformationT getTranslatedLocally(const SVector3T<T>& translation) const {
            STransformationT toReturn = *this;
            return toReturn.translateLocally(translation);
        }

        STransformationT& rotate(const SQuat<T>& _rotation) {
            rotation = _rotation * rotation;
            return *this;
        }

        STransformationT getRotated(const SQuat<T>& _rotation) const {
            STransformationT toReturn = *this;
            return toReturn.rotate(_rotation);
        }

        STransformationT& rotateLocally(const SQuat<T>& _rotation) {
            rotation *= _rotation;
            return *this;
        }

        STransformationT getRotatedLocally(const SQuat<T>& _rotation) const {
            STransformationT toReturn = *this;
            return toReturn.rotateLocally(_rotation);
        }

        STransformationT& scaleBy(const SScale3T<T>& _scale) {
            scale *= _scale;
            return *this;
        }

        STransformationT getScaled(const SScale3T<T>& _scale) const {
            STransformationT toReturn = *this;
            return toReturn.scaleBy(_scale);
        }

        STransformationT& reset() {
            return *this = STransformationT{};
        }

        SVector3T<T> getForwardVector() const {
            return rotation.getForwardVector();
        }

        SVector3T<T> getRightVector() const {
            return rotation.getRightVector();
        }

        SVector3T<T> getUpVector() const {
            return rotation.getUpVector();
        }

        static STransformationT lerp(const STransformationT& start, const STransformationT& end, T alpha) {
            return STransformationT(
                SVector3T<T>::lerp(start.position, end.position, alpha),
                SQuat<T>::slerp(start.rotation, end.rotation, alpha),
                SScale3T<T>::lerp(start.scale, end.scale, alpha)
            );
        }

        STransformationT lerp(const STransformationT& end, T alpha) const {
            return lerp(*this, end, alpha);
        }
    };

    using STransformation = STransformationT<double>;
    using STransformationSmall = STransformationT<float>;
}