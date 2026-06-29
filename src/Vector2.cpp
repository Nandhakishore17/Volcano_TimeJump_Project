#include "Vector2.h"
#include <cmath>

Vector2::Vector2() {
    x = y = 0.0f;
}

Vector2::Vector2(float x, float y) {
    this->x = x;
    this->y = y;
}

Vector2::~Vector2() {}

float Vector2::Length() const {
    return sqrtf(x * x + y * y);
}

float Vector2::LengthSquared() const {
    return (x * x + y * y);
}

Vector2 Vector2::Normalised() const {
    float len = Length();
    if (len == 0.0f) return Vector2(0, 0);
    return Vector2(x / len, y / len);
}

void Vector2::Normalise() {
    float len = Length();
    if (len == 0.0f) return;
    x /= len;
    y /= len;
}

float Vector2::Dot(const Vector2& other) const {
    return (x * other.x) + (y * other.y);
}
