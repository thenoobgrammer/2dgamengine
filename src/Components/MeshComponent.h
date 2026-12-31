#pragma once

#include <vector>
#include <string>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

struct Texture {
    unsigned int id;
    std::string type;
};

struct MeshComponent {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    glm::vec3 color;

    MeshComponent(
        std::vector<Vertex> vertices = {},
        std::vector<unsigned int> indices = {},
        glm::vec3 color = glm::vec3(0, 255, 0)
    ): vertices(vertices), indices(indices), color(color) {};
};