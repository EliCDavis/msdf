//
// Created by elida on 9/27/2025.
//

#ifndef MSDF_LINE_H
#define MSDF_LINE_H
#include "Vector2.h"


class Line {
    Vector2 p1;
    Vector2 p2;

    public:
    Line(Vector2, Vector2);

    [[nodiscard]] bool Intersects(Line) const;
};


#endif //MSDF_LINE_H