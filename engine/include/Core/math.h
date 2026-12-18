#pragma once

#include <cmath>
#include <concepts>
#include <algorithm>
#include <cmath>
#include <numbers>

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

    struct SFloat3 {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        SFloat3() = default;

        SFloat3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {

        }

        SFloat3(float v) : x(v), y(v), z(v) {

        }

        SFloat3& operator+=(const SFloat3& other) {
            x += other.x;
            y += other.y;
            z += other.z;
            return *this;
        }

        SFloat3 operator+(const SFloat3& other) const {
            SFloat3 toReturn = *this;
            return toReturn += other;
        }

        SFloat3& operator+=(float v) {
            x += v;
            y += v;
            z += v;
            return *this;
        }

        SFloat3 operator+(float v) const {
            SFloat3 toReturn = *this;
            return toReturn += v;
        }

        SFloat3& operator*=(const SFloat3& other) {
            x *= other.x;
            y *= other.y;
            z *= other.z;
            return *this;
        }

        SFloat3 operator*(const SFloat3& other) const {
            SFloat3 toReturn = *this;
            return toReturn *= other;
        }

        SFloat3& operator*=(float v) {
            x *= v;
            y *= v;
            z *= v;
            return *this;
        }

        SFloat3 operator*(float v) const {
            SFloat3 toReturn = *this;
            toReturn *= v;
            return toReturn;
        }

        SFloat3& operator-=(const SFloat3& other) {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            return *this;
        }

        SFloat3 operator-(const SFloat3& other) const {
            SFloat3 toReturn = *this;
            toReturn -= other;
            return toReturn;
        }

        SFloat3& operator-=(float v) {
            x -= v;
            y -= v;
            z -= v;
            return *this;
        }

        SFloat3 operator-(float v) const {
            SFloat3 toReturn = *this;
            return toReturn -= v;
        }

        SFloat3& operator/=(const SFloat3& other) {
            x /= other.x;
            y /= other.y;
            z /= other.z;

            return *this;
        }

        SFloat3 operator/(const SFloat3& other) const {
            SFloat3 toReturn = *this;
            return toReturn /= other;
        }

        SFloat3& operator/=(float v) {
            x /= v;
            y /= v;
            z /= v;

            return *this;
        }

        SFloat3 operator/(float v) const {
            SFloat3 toReturn = *this;
            return toReturn /= v;
        }

        bool isNaN() const {
            return std::isnan(x) || std::isnan(y) || std::isnan(z);
        }

        bool isINF() const {
            return std::isinf(x) || std::isinf(y) || std::isinf(z);
        }

        float magnitudeSquared() const {
            return x * x + y * y + z * z;
        }

        float magnitude() const {
            return std::sqrt(magnitudeSquared());
        }

        bool operator<(const SFloat3& other) const {
            return magnitudeSquared() < other.magnitudeSquared();
        }

        bool operator<=(const SFloat3& other) const {
            return magnitudeSquared() <= other.magnitudeSquared();
        }

        bool operator>(const SFloat3& other) const {
            return magnitudeSquared() > other.magnitudeSquared();
        }

        bool operator>=(const SFloat3& other) const {
            return magnitudeSquared() >= other.magnitudeSquared();
        }

        bool operator==(const SFloat3& other) const {
            return (x == other.x) && (y == other.y) && (z == other.z);
        }

        bool operator!=(const SFloat3& other) const {
            return !(*this == other);
        }

        SFloat3& normalize() {
            float m = magnitude();
            x /= m;
            y /= m;
            z /= m;
            return *this;
        }

        SFloat3 getNormalized() const {
            SFloat3 toReturn = *this;
            return toReturn.normalize();
        }
    };

    struct SFloat4 {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float w = 0.0f;

        SFloat4() = default;

        SFloat4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {

        }

        SFloat4(float v) : x(v), y(v), z(v), w(v) {

        }

        SFloat4(const SFloat3& other) : x(other.x), y(other.y), z(other.z), w(0.0f) { }

        SFloat4& operator+=(const SFloat4& other) {
            x += other.x;
            y += other.y;
            z += other.z;
            w += other.w;
            return *this;
        }

        SFloat4 operator+(const SFloat4& other) const {
            SFloat4 toReturn = *this;
            return toReturn += other;
        }

        SFloat4& operator+=(float v) {
            x += v;
            y += v;
            z += v;
            w += v;
            return *this;
        }

        SFloat4 operator+(float v) const {
            SFloat4 toReturn = *this;
            return toReturn += v;
        }

        SFloat4& operator*=(const SFloat4& other) {
            x *= other.x;
            y *= other.y;
            z *= other.z;
            w *= other.w;
            return *this;
        }

        SFloat4 operator*(const SFloat4& other) const {
            SFloat4 toReturn = *this;
            return toReturn *= other;
        }

        SFloat4& operator*=(float v) {
            x *= v;
            y *= v;
            z *= v;
            w *= v;
            return *this;
        }

        SFloat4 operator*(float v) const {
            SFloat4 toReturn = *this;
            return toReturn *= v;
        }

        SFloat4& operator-=(const SFloat4& other) {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            w -= other.w;
            return *this;
        }

        SFloat4 operator-(const SFloat4& other) const {
            SFloat4 toReturn = *this;
            return toReturn -= other;
        }

        SFloat4& operator-=(float v) {
            x -= v;
            y -= v;
            z -= v;
            w -= v;
            return *this;
        }

        SFloat4 operator-(float v) const {
            SFloat4 toReturn = *this;
            return toReturn -= v;
        }

        SFloat4& operator/=(const SFloat4& other) {
            x /= other.x;
            y /= other.y;
            z /= other.z;
            w /= other.w;
            return *this;
        }

        SFloat4 operator/(const SFloat4& other) const {
            SFloat4 toReturn = *this;
            return toReturn /= other;
        }

        SFloat4& operator/=(float v) {
            x /= v;
            y /= v;
            z /= v;
            w /= v;
            return *this;
        }

        SFloat4 operator/(float v) const {
            SFloat4 toReturn = *this;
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

        float magnitudeSquared() const {
            return x * x + y * y + z * z + w * w;
        }

        float magnitude() const {
            return std::sqrt(magnitudeSquared());
        }

        bool operator<(const SFloat4& other) const {
            return magnitudeSquared() < other.magnitudeSquared();
        }

        bool operator<=(const SFloat4& other) const {
            return magnitudeSquared() <= other.magnitudeSquared();
        }

        bool operator>(const SFloat4& other) const {
            return magnitudeSquared() > other.magnitudeSquared();
        }

        bool operator>=(const SFloat4& other) const {
            return magnitudeSquared() >= other.magnitudeSquared();
        }

        bool operator==(const SFloat4& other) const {
            return (x == other.x) &&
                (y == other.y) &&
                (z == other.z) &&
                (w == other.w);
        }

        bool operator!=(const SFloat4& other) const {
            return !(*this == other);
        }

        SFloat4& normalize() {
            float m = magnitude();
            x /= m;
            y /= m;
            z /= m;
            w /= m;
            return *this;
        }

        SFloat4 getNormalized() const {
            SFloat4 toReturn = *this;
            return toReturn.normalize();
        }
    };

    struct SPosition3D : public SFloat3 {
        // TODO position specific functions
    };

    struct SRotation3D : public SFloat3 {
        // TODO euler rotation specific functions
    };

    struct SScale3D : public SFloat3 {
        // TODO Scale specific functions
    };

    using Vector3D = SFloat3;

    struct SQuat { 
        /*
            sin^2(theta) + cos^2(theta) = 1
            sin^2(theta) = x^2 + y^2 + z^2
            cos^2(theta) = w^2
            x^2 + y^2 + z^2 + w^2 = 1
            axis = { a, b, c }
            s = sin(theta / 2)
            x = axis.a * s
            y = axis.b * s
            z = axis.c * s
            w = cos(theta / 2)
        */
    private:
        SFloat4 data{ 0.0f, 0.0f, 0.0f, 1.0f };

        SQuat& multiplyInPlace(const SQuat& other) {
            float x = data.w * other.data.x + data.x * other.data.w + data.y * other.data.z - data.z * other.data.y;
            float y = data.w * other.data.y - data.x * other.data.z + data.y * other.data.w + data.z * other.data.x;
            float z = data.w * other.data.z + data.x * other.data.y - data.y * other.data.x + data.z * other.data.w;
            float w = data.w * other.data.w - data.x * other.data.x - data.y * other.data.y - data.z * other.data.z;

            data = SFloat4(x, y, z, w);
            return *this;
        }

        SQuat multiply(const SQuat& other) const {
            SQuat toReturn = *this;
            return toReturn.multiplyInPlace(other);
        }

        static SQuat makeFromSFloat3(const SFloat3& other) {
            SQuat toReturn;
            toReturn.data = SFloat4(other);
            return toReturn;
        }
    public:
        const SFloat4& getData() const {
            return data;
        }

        SQuat() = default;

        SQuat(const SFloat3& axis, float angleDeg) {
            SFloat3 normalizedAxis = axis.getNormalized();

            float halfAngleRad = angleDeg * (std::numbers::pi_v<float> / 360.0f);

            float sHalf = std::sin(halfAngleRad);
            float cHalf = std::cos(halfAngleRad);

            data = SFloat4(
                normalizedAxis.x * sHalf,
                normalizedAxis.y * sHalf,
                normalizedAxis.z * sHalf,
                cHalf
            );
        }

        SQuat(const SRotation3D& rot) {
            float sx = std::sin(rot.x / 2.0f);
            float sy = std::sin(rot.y / 2.0f);
            float sz = std::sin(rot.z / 2.0f);

            float cx = std::cos(rot.x / 2.0f);
            float cy = std::cos(rot.y / 2.0f);
            float cz = std::cos(rot.z / 2.0f);

            data = SFloat4(
                sx * cy * cz - cx * sy * sz,
                cx * sy * cz + sx * cy * sz,
                cx * cy * sz - sx * sy * cz,
                cx * cy * cz + sx * sy * sz
            );

            normalize();
        }

        SQuat(float x, float y, float z, float w) : data(x, y, z, w) {
            normalize();
        }

        explicit SQuat(const SFloat4& other) : data{ other } {
            normalize();
        }

        explicit SQuat(const SFloat3& other) : data(other) {
            normalize();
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

        Vector3D getRotatedVector(const Vector3D& other) const {
            Vector3D toReturn = other;
            return rotateVector(toReturn);
        }

        Vector3D& rotateVector(Vector3D& other) const {
            SQuat rotated = multiply(makeFromSFloat3(other)).multiply(getInversed());
            
            other.x = rotated.data.x;
            other.y = rotated.data.y;
            other.z = rotated.data.z;
            
            return other;
        }
    };

    struct SRGBA : public SFloat4 {
        // TODO RGBA specific functions
    };

    struct SRGB : public SFloat3 {
        // TODO RGB specific functions
    };

    struct STransformation {
        SPosition3D position;
        SQuat rotation;
        SScale3D scale;

        // TODO Transformation specific functions.
    };
}