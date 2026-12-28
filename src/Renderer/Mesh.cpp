#include "Mesh.h"

#include "glm/glm.hpp"
#include <vector>

Mesh::Mesh(
    const std::vector<Vertex>& vertices,
    const std::vector<unsigned int>& indices) {
    this->vertices = vertices;
    this->indices = indices;
    this->textures = textures;
}

void Mesh::Draw() {
}
