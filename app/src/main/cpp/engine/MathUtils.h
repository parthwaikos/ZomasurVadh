#pragma once

#include <cmath>
#include <random>
#include <algorithm>

namespace Engine {

constexpr float PI = 3.14159265358979323846f;
constexpr float TWO_PI = PI * 2.0f;
constexpr float HALF_PI = PI * 0.5f;

inline float degToRad(float deg) {
    return deg * (PI / 180.0f);
}

inline float radToDeg(float rad) {
    return rad * (180.0f / PI);
}

template <typename T>
inline T clamp(T val, T minVal, T maxVal) {
    return (val < minVal) ? minVal : ((val > maxVal) ? maxVal : val);
}

inline float lerp(float a, float b, float t) {
    return a + (b - a) * clamp(t, 0.0f, 1.0f);
}

inline float randomFloat(float min, float max) {
    static thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}

inline int randomInt(int min, int max) {
    static thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    constexpr Vec2() = default;
    constexpr Vec2(float inX, float inY) : x(inX), y(inY) {}

    Vec2 operator+(const Vec2& other) const {
        return Vec2(x + other.x, y + other.y);
    }

    Vec2 operator-(const Vec2& other) const {
        return Vec2(x - other.x, y - other.y);
    }

    Vec2 operator*(float scalar) const {
        return Vec2(x * scalar, y * scalar);
    }

    Vec2 operator/(float scalar) const {
        if (std::abs(scalar) > 1e-6f) {
            return Vec2(x / scalar, y / scalar);
        }
        return Vec2(0.0f, 0.0f);
    }

    Vec2 operator*(const Vec2& other) const {
        return Vec2(x * other.x, y * other.y);
    }

    Vec2 operator/(const Vec2& other) const {
        return Vec2(
            std::abs(other.x) > 1e-6f ? x / other.x : 0.0f,
            std::abs(other.y) > 1e-6f ? y / other.y : 0.0f
        );
    }

    Vec2 operator-() const {
        return Vec2(-x, -y);
    }

    Vec2& operator+=(const Vec2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    Vec2& operator-=(const Vec2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    Vec2& operator*=(float scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    Vec2& operator/=(float scalar) {
        if (std::abs(scalar) > 1e-6f) {
            x /= scalar;
            y /= scalar;
        } else {
            x = 0.0f;
            y = 0.0f;
        }
        return *this;
    }

    bool operator==(const Vec2& other) const {
        return std::abs(x - other.x) < 1e-5f && std::abs(y - other.y) < 1e-5f;
    }

    bool operator!=(const Vec2& other) const {
        return !(*this == other);
    }

    float lengthSquared() const {
        return x * x + y * y;
    }

    float length() const {
        return std::sqrt(lengthSquared());
    }

    Vec2 normalized() const {
        float len = length();
        if (len > 1e-6f) {
            return Vec2(x / len, y / len);
        }
        return Vec2(0.0f, 0.0f);
    }

    float dot(const Vec2& other) const {
        return x * other.x + y * other.y;
    }

    float distance(const Vec2& other) const {
        return (*this - other).length();
    }

    float distanceSquared(const Vec2& other) const {
        return (*this - other).lengthSquared();
    }

    float angle() const {
        return std::atan2(y, x);
    }

    static Vec2 fromAngle(float angleRadians) {
        return Vec2(std::cos(angleRadians), std::sin(angleRadians));
    }
};

inline Vec2 operator*(float scalar, const Vec2& vec) {
    return vec * scalar;
}

struct Rect {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;

    constexpr Rect() = default;
    constexpr Rect(float inX, float inY, float inW, float inH)
        : x(inX), y(inY), w(inW), h(inH) {}

    bool contains(const Vec2& point) const {
        return point.x >= x && point.x <= (x + w) &&
               point.y >= y && point.y <= (y + h);
    }

    bool contains(float px, float py) const {
        return px >= x && px <= (x + w) &&
               py >= y && py <= (y + h);
    }

    bool intersects(const Rect& other) const {
        return !(x + w < other.x || other.x + other.w < x ||
                 y + h < other.y || other.y + other.h < y);
    }

    Vec2 getCenter() const {
        return Vec2(x + w * 0.5f, y + h * 0.5f);
    }

    float left() const { return x; }
    float right() const { return x + w; }
    float top() const { return y; }
    float bottom() const { return y + h; }
};

} // namespace Engine
