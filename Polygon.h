//
// Created by elida on 9/27/2025.
//

#ifndef MSDF_POLYGON_H
#define MSDF_POLYGON_H
#include <vector>

#include "Vector2.h"
#include "Vector3.h"


class Polygon {

public:
    explicit Polygon(std::vector<Vector2>);

    [[nodiscard]] float Distance(Vector2) const;
    [[nodiscard]] Vector3 Distance3(Vector2) const;

private:
    std::vector<Vector2> points;
    std::vector<Vector3> colors;

    [[nodiscard]] float Alignment(Vector2 point, int a, int b) const;
    [[nodiscard]] float DistanceFromSegment(Vector2 point, int a, int b) const;
    [[nodiscard]] Vector2 ClosestPointOnSegment(Vector2 point, int a, int b) const;

    [[nodiscard]] float PseudoDistanceFromSegment(Vector2 point, int a, int b) const;
    [[nodiscard]] Vector2 UnclampedPointOnSegment(Vector2 point, int a, int b) const;

    [[nodiscard]] bool Inside(Vector2 point) const;
};


#endif //MSDF_POLYGON_H