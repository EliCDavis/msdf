//
// Created by elida on 9/28/2025.
//

#include "Scene.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <memory>

#include "stb_image_write.h"

void Scene::Render(const std::string &filename) const {
    std::unique_ptr<unsigned char[]> data(new unsigned char[width * height * 3]);

    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            auto p = Vector2(x/(float)width, y/(float)height);
            auto dist = (shapes.Distance3(p) / 2.f) + Vector3(0.5, 0.5, 0.5);

            int start = (x + y * width) * 3;
            data[start] = (dist.X() * 255);
            data[start + 1] = (dist.Y() * 255);
            data[start + 2] = (dist.Z() * 255);
            // data[start+2] = dist;
        }
    }

    stbi_write_png(filename.c_str(), width, height, 3, data.get(), width * 3);
}
