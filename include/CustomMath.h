/**
 * @file CustomMath.h
 * @brief Custom mathematical library for 3D graphics operations.
 */

#pragma once

#include <cmath>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#define glBindVertexArray glBindVertexArrayAPPLE
#define glGenVertexArrays glGenVertexArraysAPPLE
#define glDeleteVertexArrays glDeleteVertexArraysAPPLE
#endif

/**
 * @namespace math
 * @brief Contains various mathematical structures and functions.
 */
namespace math {

/**
 * @struct Vec2
 * @brief Simple 2D vector.
 */
struct Vec2 {
    float x, y;
    Vec2(float x = 0, float y = 0) : x(x), y(y) {}
};

/**
 * @struct Vec4
 * @brief 4D vector, often used for colors or homogeneous coordinates.
 */
struct Vec4 {
    float x, y, z, w;
    Vec4(float x = 0, float y = 0, float z = 0, float w = 0) : x(x), y(y), z(z), w(w) {}
    
    /** @brief Linear interpolation between two Vec4 vectors. */
    static Vec4 lerp(const Vec4& a, const Vec4& b, float t) {
        return Vec4(
            a.x + (b.x - a.x) * t,
            a.y + (b.y - a.y) * t,
            a.z + (b.z - a.z) * t,
            a.w + (b.w - a.w) * t
        );
    }
};

/**
 * @struct Vec3
 * @brief 3D vector for positions, directions, and scales.
 */
struct Vec3 {
    float x, y, z;
    Vec3(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
    Vec3 operator+(const Vec3& rhs) const { return Vec3(x + rhs.x, y + rhs.y, z + rhs.z); }
    Vec3 operator-(const Vec3& rhs) const { return Vec3(x - rhs.x, y - rhs.y, z - rhs.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    
    /** @return Magnitude of the vector. */
    static float length(const Vec3& v) { return std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z); }
    /** @return Unit vector in the same direction. */
    static Vec3 normalize(const Vec3& v) {
        float l = length(v);
        if (l < 0.0001f) return Vec3(0, 0, 0);
        return Vec3(v.x / l, v.y / l, v.z / l);
    }
    /** @return Distance between two points in 3D space. */
    static float distance(const Vec3& a, const Vec3& b) {
        return length(a - b);
    }
};

/**
 * @struct Mat4
 * @brief 4x4 matrix for transformations, stored in column-major order.
 */
struct Mat4 {
    float m[16]; /**< Matrix elements in column-major order. */

    /** @brief Initializes an empty matrix. */
    Mat4() {
        for (int i = 0; i < 16; ++i) m[i] = 0;
    }

    /** @return An identity matrix. */
    static Mat4 identity() {
        Mat4 res;
        res.m[0] = res.m[5] = res.m[10] = res.m[15] = 1.0f;
        return res;
    }

    /** @brief Creates a translation matrix. */
    static Mat4 translate(const Vec3& v) {
        Mat4 res = identity();
        res.m[12] = v.x;
        res.m[13] = v.y;
        res.m[14] = v.z;
        return res;
    }

    /** @brief Creates a scaling matrix. */
    static Mat4 scale(const Vec3& v) {
        Mat4 res = identity();
        res.m[0] = v.x;
        res.m[5] = v.y;
        res.m[10] = v.z;
        return res;
    }

    /** @brief Creates a rotation matrix around a custom axis. */
    static Mat4 rotate(float angleDeg, const Vec3& axis) {
        Mat4 res = identity();
        float rad = angleDeg * (M_PI / 180.0f);
        float c = std::cos(rad);
        float s = std::sin(rad);
        float t = 1.0f - c;

        float x = axis.x, y = axis.y, z = axis.z;

        res.m[0] = t * x * x + c;
        res.m[1] = t * x * y + s * z;
        res.m[2] = t * x * z - s * y;

        res.m[4] = t * x * y - s * z;
        res.m[5] = t * y * y + c;
        res.m[6] = t * y * z + s * x;

        res.m[8] = t * x * z + s * y;
        res.m[9] = t * y * z - s * x;
        res.m[10] = t * z * z + c;

        return res;
    }

    /** @brief Creates a perspective projection matrix. */
    static Mat4 perspective(float fovDeg, float aspect, float near, float far) {
        Mat4 res;
        float f = 1.0f / std::tan(fovDeg * (M_PI / 180.0f) * 0.5f);
        res.m[0] = f / aspect;
        res.m[5] = f;
        res.m[10] = (far + near) / (near - far);
        res.m[11] = -1.0f;
        res.m[14] = (2.0f * far * near) / (near - far);
        return res;
    }

    /** @brief Creates a look-at view matrix. */
    static Mat4 lookAt(const Vec3& eye, const Vec3& center, const Vec3& up) {
        Vec3 f(center.x - eye.x, center.y - eye.y, center.z - eye.z);
        // Normalize f
        float lenF = std::sqrt(f.x*f.x + f.y*f.y + f.z*f.z);
        f.x /= lenF; f.y /= lenF; f.z /= lenF;

        // s = f x up
        Vec3 s(f.y * up.z - f.z * up.y, f.z * up.x - f.x * up.z, f.x * up.y - f.y * up.x);
        float lenS = std::sqrt(s.x*s.x + s.y*s.y + s.z*s.z);
        s.x /= lenS; s.y /= lenS; s.z /= lenS;

        // u = s x f
        Vec3 u(s.y * f.z - s.z * f.y, s.z * f.x - s.x * f.z, s.x * f.y - s.y * f.x);

        Mat4 res = identity();
        res.m[0] = s.x;
        res.m[4] = s.y;
        res.m[8] = s.z;
        res.m[1] = u.x;
        res.m[5] = u.y;
        res.m[9] = u.z;
        res.m[2] = -f.x;
        res.m[6] = -f.y;
        res.m[10] = -f.z;
        res.m[12] = -(s.x * eye.x + s.y * eye.y + s.z * eye.z);
        res.m[13] = -(u.x * eye.x + u.y * eye.y + u.z * eye.z);
        res.m[14] = (f.x * eye.x + f.y * eye.y + f.z * eye.z);
        return res;
    }

    /** @brief Creates an orthographic projection matrix. */
    static Mat4 ortho(float left, float right, float bottom, float top, float near, float far) {
        Mat4 res = identity();
        res.m[0] = 2.0f / (right - left);
        res.m[5] = 2.0f / (top - bottom);
        res.m[10] = -2.0f / (far - near);
        res.m[12] = -(right + left) / (right - left);
        res.m[13] = -(top + bottom) / (top - bottom);
        res.m[14] = -(far + near) / (far - near);
        return res;
    }

    /** @brief Matrix-Matrix multiplication. */
    Mat4 operator*(const Mat4& rhs) const {
        Mat4 res;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                for (int k = 0; k < 4; ++k) {
                    res.m[i + j * 4] += m[i + k * 4] * rhs.m[k + j * 4];
                }
            }
        }
        return res;
    }

    /** @brief Matrix-Vector multiplication. */
    Vec4 operator*(const Vec4& v) const {
        return Vec4(
            m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12] * v.w,
            m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13] * v.w,
            m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14] * v.w,
            m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15] * v.w
        );
    }
};

} // namespace math
