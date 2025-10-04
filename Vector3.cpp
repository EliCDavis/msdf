//
// Created by elida on 10/2/2025.
//

#include "Vector3.h"

Vector3::Vector3() : x(0), y(0), z(0) {
}

Vector3::Vector3(const float x, const float y, const float z) : x(x), y(y), z(z) {
}

float Vector3::X() const {
    return x;
}

float Vector3::Y() const {
    return y;
}

float Vector3::Z() const {
    return z;
}

float Vector3::operator*(const Vector3 &other) const {
    return (x * other.x) + (y * other.y) + (z * other.z);
}

Vector3 Vector3::operator/(const float &other) const {
    return Vector3(x / other, y / other, z / other);
}

Vector3 Vector3::operator*(float i) const {
    return Vector3(x * i, y * i, z * i);
}

Vector3 Vector3::operator-() {
    return Vector3(-x, -y, z);
}

Vector3 Vector3::operator+(const Vector3 &vector3) const {
    return Vector3(x + vector3.x, y + vector3.y, z + vector3.z);
}

