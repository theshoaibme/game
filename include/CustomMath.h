#pragma once

#include <cmath>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace math {

struct Vec2 {
    float x, y;
    Vec2(float x = 0, float y = 0) : x(x), y(y) {}
};

struct Vec4 {
    float x, y, z, w;
    Vec4(float x = 0, float y = 0, float z = 0, float w = 0) : x(x), y(y), z(z), w(w) {}
};

struct Vec3 {
    float x, y, z;
    Vec3(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
};

struct Mat4 {
    float m[16]; // Column-major

    Mat4() {
        for (int i = 0; i < 16; ++i) m[i] = 0;
    }

    static Mat4 identity() {
        Mat4 res;
        res.m[0] = res.m[5] = res.m[10] = res.m[15] = 1.0f;
        return res;
    }

    static Mat4 translate(const Vec3& v) {
        Mat4 res = identity();
        res.m[12] = v.x;
        res.m[13] = v.y;
        res.m[14] = v.z;
        return res;
    }

    static Mat4 scale(const Vec3& v) {
        Mat4 res = identity();
        res.m[0] = v.x;
        res.m[5] = v.y;
        res.m[10] = v.z;
        return res;
    }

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
};

} // namespace math
