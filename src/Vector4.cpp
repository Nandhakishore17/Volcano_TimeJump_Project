#include "Vector4.h"
#include <cmath>

Vector4::Vector4() {
    x = y = z = w = 0.0f;
}

Vector4::Vector4(float x, float y, float z, float w) {
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

Vector4::~Vector4() {}

float Vector4::Length() const {
    return sqrtf(x * x + y * y + z * z + w * w);
}

float Vector4::LengthSquared() const {
    return (x * x + y * y + z * z + w * w);
}

Vector4 Vector4::Normalised() const {
    float len = Length();
    if (len == 0.0f) return Vector4(0, 0, 0, 0);
    return Vector4(x / len, y / len, z / len, w / len);
}

void Vector4::Normalise() {
    float len = Length();
    if (len == 0.0f) return;
    x /= len;
    y /= len;
    z /= len;
    w /= len;
}

float Vector4::Dot(const Vector4& rhs) const {
    return (x * rhs.x) + (y * rhs.y) + (z * rhs.z) + (w * rhs.w);
}
