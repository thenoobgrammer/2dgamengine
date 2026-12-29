#pragma once
#include "../Components/MeshComponent.h"

struct MeshData {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
};

class MeshFactory {
public:
    MeshFactory() = default;
    ~MeshFactory() = default;

    MeshData CreatePlane();
    MeshData CreateCube();
};