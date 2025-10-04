//
// Created by elida on 9/27/2025.
//

#include "Vector2.h"

#include <cmath>

Vector2::Vector2(float x, float y) {
    this->x = x;
    this->y = y;
}

float Vector2::X() const {
    return this->x;
}

float Vector2::Y() const {
    return this->y;
}

Vector2 Vector2::operator*(const float &scale) const {
    return {x * scale, y * scale};
}

Vector2 Vector2::operator+(const Vector2 &other) const {
    return {x + other.x, y + other.y};
}

Vector2 Vector2::operator-(const Vector2 &other) const {
    return {x - other.x, y - other.y};
}

float Vector2::Dot(const Vector2 other) const {
    return (x * other.x) + (y * other.y);
}

float Vector2::Distance(const Vector2 other) const {
    const float xDist = x - other.x;
    const float yDist = y - other.y;
    return sqrtf((xDist * xDist) + (yDist * yDist));
}

Vector2 Vector2::Normalize() const {
    auto d = Length();
    return {x / d, y / d};
}

float Vector2::Length() const {
    return std::sqrt(x * x + y * y);
}
