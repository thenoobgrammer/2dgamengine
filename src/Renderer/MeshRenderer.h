#pragma once

#include <vector>
#include <glad/glad.h>

#include "../Components/MeshComponent.h"

class MeshRenderer {
    public:
        std::vector<Vertex>       vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture>      textures;

        MeshRenderer(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
        void Draw();

    private:
        GLuint VAO, VBO, EBO;
        int indexCount;

        void setupMesh();
};
