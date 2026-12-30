#pragma once

#include "libs/glad_loader_docs.h"
#include <glm/glm.hpp>
#include <memory>
#include <cmath>
#include "../textured_model.h"

static float getAbyssWidth(float t)
{
    return 0.7f + 49.3f * std::pow(1.0f - t, 0.88f);
}

static constexpr float ABYSS_DEPTH = -55.0f;

static float getAbyssFloorHeight(float x, float z)
{
    return ABYSS_DEPTH
        + 0.18f * std::sin(x * 0.16f)
        * std::cos(z * 0.09f)
        + 0.08f * std::sin(z * 0.23f);
}

class Terrain
{
public:
    Terrain();
    ~Terrain();

    Terrain(const Terrain&) = delete;
    Terrain& operator=(const Terrain&) = delete;

    void draw(
        GLuint shaderProgram,
        const glm::mat4& view,
        const glm::mat4& projection,
        const glm::vec3& cameraPosition
    );

private:
    std::unique_ptr<TexturedModel> terrainModel;
    std::unique_ptr<TexturedModel> abyssFloorModel;

    GLuint sandTexture = 0;

    void generateMesh();
    void generateAbyssFloor();

    bool loadSandTexture(const char* path);
};