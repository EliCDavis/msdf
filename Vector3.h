//
// Created by elida on 10/2/2025.
//

#ifndef MSDF_VECTOR3_H
#define MSDF_VECTOR3_H


class Vector3 {
    float x;
    float y;
    float z;

public:
    Vector3();
    Vector3(float x, float y, float z);
    [[nodiscard]] float X() const;
    [[nodiscard]] float Y() const;
    [[nodiscard]] float Z() const;
    float operator*(const Vector3& other) const;
    Vector3 operator/(const float& other) const;

    bool operator==(const Vector3 & vector3) const = default;

    Vector3 operator*(float i) const;

    Vector3 operator-();

    Vector3 operator+(const Vector3 & vector3) const;
};


#endif //MSDF_VECTOR3_H