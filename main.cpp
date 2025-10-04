#include "Polygon.h"
#include "Scene.h"
#include "Vector2.h"

int main() {
    const int width = 20;
    const int height = 20;


    auto lineData = std::vector<Vector2>();
    lineData.emplace_back(.2, .2);
    lineData.emplace_back(.8, .2);
    lineData.emplace_back(.8, .8);
    lineData.emplace_back(.2, .8);
    const auto line = Polygon(lineData);

    auto scene = Scene(width, height, line);

    scene.Render("test.png");

    return 0;
}