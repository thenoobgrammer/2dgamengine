

#include "MeshFactory.h"

MeshData MeshFactory::CreatePlane() {
    std::vector<Vertex> vertices = {
        {{-5.0f, 0.0f, -5.0f}},   // 0
        {{ 5.0f, 0.0f, -5.0f}},   // 1
        {{ 5.0f, 0.0f,  5.0f}},   // 2
        {{-5.0f, 0.0f,  5.0f}}    // 3
    };

    std::vector<unsigned int> indices = {
        0, 1, 2,
        0, 2, 3
    };

    return {vertices, indices};
}

MeshData MeshFactory::CreateCube() {
    std::vector<Vertex> vertices = {
        {{-0.5f, -0.5f, -0.5f}},   // 0
        {{-0.5f,  0.5f, -0.5f}},   // 1
        {{ 0.5f,  0.5f, -0.5f}},   // 2
        {{ 0.5f, -0.5f, -0.5f}},   // 3

        {{-0.5f, -0.5f,  0.5f}},   // 4
        {{-0.5f,  0.5f,  0.5f}},   // 5
        {{ 0.5f,  0.5f,  0.5f}},   // 6
        {{ 0.5f, -0.5f,  0.5f}}    // 7
    };

    std::vector<unsigned int> indices = {
        0, 1, 2,   0, 2, 3,
        4, 5, 6,   4, 6, 7,
        0, 1, 5,   0, 5, 4,
        3, 2, 6,   3, 6, 7,
        0, 3, 7,   0, 7, 4,
        1, 2, 6,   1, 6, 5
      };

    return {vertices, indices};
}

