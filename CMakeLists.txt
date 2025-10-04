cmake_minimum_required(VERSION 4.0)
project(msdf)

set(CMAKE_CXX_STANDARD 20)

add_executable(msdf main.cpp
        Vector2.cpp
        Vector2.h
        Line.cpp
        Line.h
        Polygon.cpp
        Polygon.h
        stb_image.h
        stb_image_write.h
        Scene.cpp
        Scene.h
        Vector3.cpp
        Vector3.h
)
