#include "Vector3.h"
#include <cmath>

Vector3::Vector3() {
    x = y = z = 0.0f;
}

Vector3::Vector3(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

Vector3::~Vector3() {}

float Vector3::Length() const {
    return sqrtf(x * x + y * y + z * z);
}

float Vector3::LengthSquared() const {
    return (x * x + y * y + z * z);
}

Vector3 Vector3::Normalised() const {
    float len = Length();
    if (len == 0.0f) return Vector3(0, 0, 0);
    return Vector3(x / len, y / len, z / len);
}

void Vector3::Normalise() {
    float len = Length();
    if (len == 0.0f) return;
    x /= len;
    y /= len;
    z /= len;
}

float Vector3::Dot(const Vector3& rhs) const {
    return (x * rhs.x) + (y * rhs.y) + (z * rhs.z);
}

Vector3 Vector3::Cross(const Vector3& rhs) const {
    return Vector3(
        y * rhs.z - z * rhs.y,
        z * rhs.x - x * rhs.z,
        x * rhs.y - y * rhs.x
    );
}
