#pragma once

#include <vector>
#include <string>
#include <glad/glad.h>

#include "glm/glm.hpp"

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

struct Texture {
    unsigned int id;
    std::string type;
};

class Mesh {
    public:

    std::vector<Vertex>       vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture>      textures;

    Mesh(
        const std::vector<Vertex>& vertices,
        const std::vector<unsigned int>& indices
        );

    void Draw();

    private:
    GLuint VAO, VBO, EBO;
    int indexCount;

    void setupMesh();
};
