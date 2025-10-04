//
// Created by elida on 9/28/2025.
//

#ifndef MSDF_SCENE_H
#define MSDF_SCENE_H
#include <string>
#include <utility>
#include "Polygon.h"
using std::vector;

class Scene {
    int width;
    int height;
    Polygon shapes;

    public:
    void Render(const std::string &filename) const;

    Scene(const int width, const int height, Polygon  shapes)
        : width(width),
          height(height),
          shapes(std::move(shapes)) {
    }
};


#endif //MSDF_SCENE_H