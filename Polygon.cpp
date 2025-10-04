//
// Created by elida on 9/27/2025.
//

#include "Polygon.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>

#include "Line.h"

// Signed distance from point P to infinite line through A->B.
// Positive if P is to the left of AB (using AB x AP), negative otherwise.
float SignedDistancePointToLine(const Vector2 &p, const Vector2 &a, const Vector2 &b) {
    float dx = b.X() - a.X();
    float dy = b.Y() - a.Y();

    // cross = AB x AP = (bx-ax)*(py - ay) - (by-ay)*(px - ax)
    float cross = dx * (p.Y() - a.Y()) - dy * (p.X() - a.X());

    float denom = std::sqrt(dx * dx + dy * dy);
    if (denom == 0.0f) return 0.0f; // degenerate edge -> zero signed distance

    return cross / denom;
}

// distance from point P to infinite line through A,B
float DistancePointToLine(const Vector2 &p, const Vector2 &a, const Vector2 &b) {
    auto dir = b - a;

    // cross product magnitude of AB and AP
    float cross = dir.X() * (a.Y() - p.Y()) - (a.X() - p.X()) * dir.Y();
    float numerator = std::abs(cross);
    float denominator = std::sqrt(dir.Dot(dir));

    return numerator / denominator;
}

// Section 4.4.1 - Algorithm 6 (pg 40)
void ColorEdges(std::vector<Vector3> &out) {
    if (out.empty()) return;

    if (out.size() == 1) {
        out[0] = Vector3(1, 1, 1);
        return;
    }

    // Cycle through 3 colors: Red, Green, Blue
    static const Vector3 palette[3] = {
        Vector3(1, 0, 1),
        Vector3(1, 1, 0),
        Vector3(0, 1, 1)
    };

    for (int i = 0; i < out.size(); ++i) {
        out[i] = palette[i % 3];
    }
}

Polygon::Polygon(std::vector<Vector2> points) {
    this->points = std::move(points);
    this->colors = std::vector<Vector3>(this->points.size());
    ColorEdges(this->colors);
}

float Polygon::Distance(const Vector2 point) const {
    float min = INFINITY;
    for (int i = 0; i < points.size() - 1; i++) {
        min = std::min(min, DistanceFromSegment(point, i, i + 1));
    }
    min = std::min(min, DistanceFromSegment(point, 0, points.size() - 1));

    if (Inside(point)) {
        return -min;
    }

    return min;
}


// Section 4.4 - Algorithm 7 (pg 41)
Vector3 Polygon::Distance3(const Vector2 point) const {
    // float min = INFINITY;
    // float orth = 0;
    // int e = 0;
    // for (int i = 0; i < points.size(); i++) {
    //     auto next = (i + 1) % points.size();
    //     auto d = DistanceFromSegment(point, i, next);
    //     if (d < min) {
    //         min = d;
    //         orth = Alignment(point, i, next);
    //         e = i;
    //     } else if (d == min) {
    //         auto align = Alignment(point, i, next);
    //         if (align > orth) {
    //             orth = align;
    //             e = i;
    //         }
    //     }
    // }
    //
    // const Vector3 pallete[4] = {
    //     Vector3(1,0,0) * 500,
    //     Vector3(0,1,0) * 500,
    //     Vector3(0, 0,1) * 500,
    //     Vector3(1,1, 0) * 500
    // };
    //
    // return pallete[e];


    float dRed = INFINITY;
    float dGreen = INFINITY;
    float dBlue = INFINITY;

    float aRed = 0;
    float aGreen = 0;
    float aBlue = 0;

    int eRed = -1;
    int eGreen = -1;
    int eBlue = -1;

    auto n = points.size();
    for (int i = 0; i < n; i++) {
        auto next = (i + 1) % n;
        auto d = DistanceFromSegment(point, i, next);
        auto align = Alignment(point, i, next);
        if (colors[i].X() != 0) {
            if (d < dRed) {
                dRed = d;
                eRed = i;
                aRed = align;
            } else if (d == dRed && aRed < align) {
                eRed = i;
                aRed = align;
            }
        }

        if (colors[i].Y() != 0) {
            if (d < dGreen) {
                dGreen = d;
                eGreen = i;
                aGreen = align;
            } else if (d == dGreen && aGreen < align) {
                eGreen = i;
                aGreen = align;
            }
        }

        if (colors[i].Z() != 0) {
            if (d < dBlue) {
                dBlue = d;
                eBlue = i;
                aBlue = align;
            } else if (d == dBlue && aBlue < align) {
                eBlue = i;
                aBlue = align;
            }
        }
    }

    float pdR = (eRed >= 0) ? PseudoDistanceFromSegment(point, eRed, (eRed + 1) % n) : INFINITY;
    float pdG = (eGreen >= 0) ? PseudoDistanceFromSegment(point, eGreen, (eGreen + 1) % n) : INFINITY;
    float pdB = (eBlue >= 0) ? PseudoDistanceFromSegment(point, eBlue, (eBlue + 1) % n) : INFINITY;

    auto v = Vector3(pdR, pdG, pdB);
    if (Inside(point)) {
        v = -v;
    }

    return v;
}

float Polygon::Alignment(Vector2 point, int a, int b) const {
    auto dir = (this->points[b] - this->points[a]).Normalize();
    return std::abs(Vector2(-dir.Y(), dir.X()).Dot((point - this->points[a]).Normalize()));
}

float Polygon::DistanceFromSegment(const Vector2 point, const int a, const int b) const {
    return ClosestPointOnSegment(point, a, b).Distance(point);
}

Vector2 Polygon::ClosestPointOnSegment(Vector2 point, const int a, const int b) const {
    const Vector2 p1 = this->points[a];
    const Vector2 p2 = this->points[b];
    auto const dir = p2 - p1;
    const float l2 = dir.Dot(dir);

    if (l2 == 0) {
        return p1;
    }
    const float t = std::clamp((point - p1).Dot(dir) / l2, 0.f, 1.f);
    return p1 + (dir * t);
}

float Polygon::PseudoDistanceFromSegment(Vector2 point, int a, int b) const {
    return UnclampedPointOnSegment(point, a, b).Distance(point);
}

Vector2 Polygon::UnclampedPointOnSegment(Vector2 point, const int a, const int b) const {
    const Vector2 p1 = this->points[a];
    const Vector2 p2 = this->points[b];
    auto const dir = p2 - p1;
    const float l2 = dir.Dot(dir);

    if (l2 == 0) {
        return p1;
    }
    const float t = (point - p1).Dot(dir) / l2;
    return p1 + (dir * t);
}

bool Polygon::Inside(Vector2 point) const {
    if (points.size() < 3) {
        return false;
    }

    const Vector2 extreme = Vector2(1000000000000, point.Y());
    const auto line = Line(point, extreme);
    int count = 0;
    for (int i = 0; i < points.size() - 1; i++) {
        if (Line(points[i], points[i + 1]).Intersects(line)) {
            count++;
        }
    }

    if (Line(points[0], points[points.size() - 1]).Intersects(line)) {
        count++;
    }

    return count % 2 == 1;
}
