//
// Created by elida on 9/27/2025.
//

#ifndef MSDF_VECTOR2_H
#define MSDF_VECTOR2_H


class Vector2 {
    float x;
    float y;

public:
    Vector2(float x, float y);
    [[nodiscard]] float X() const;
    [[nodiscard]] float Y() const;
    Vector2 operator*(const float& other) const;
    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;

    [[nodiscard]] float Dot(Vector2) const;
    [[nodiscard]] float Distance(Vector2) const;
    [[nodiscard]] Vector2 Normalize() const;
    [[nodiscard]] float Length() const;
};


#endif //MSDF_VECTOR2_H