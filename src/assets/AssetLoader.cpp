#include "AssetLoader.h"
#include <cmath> // For sphere generation

std::map<QString, std::shared_ptr<Texture>> AssetLoader::s_textureCache;

std::unique_ptr<Mesh> AssetLoader::createCubeMesh() {
    std::vector<Vertex> vertices = {
        // positions          // normals           // texture coords
        // Back face
        {{-0.5f, -0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {0.0f, 1.0f}},

        // Front face
        {{-0.5f, -0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}},

        // Left face
        {{-0.5f,  0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}},
        {{-0.5f,  0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},

        // Right face
        {{ 0.5f,  0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
        {{ 0.5f,  0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}},
        {{ 0.5f, -0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}},

        // Bottom face
        {{-0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}},
        {{ 0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 1.0f}},
        {{ 0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}},

        // Top face
        {{-0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}},
        {{-0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 0.0f}}
    };

    std::vector<unsigned int> indices(vertices.size());
    std::iota(indices.begin(), indices.end(), 0); // Fill with 0, 1, 2, ...

    return std::make_unique<Mesh>(std::move(vertices), std::move(indices));
}

std::unique_ptr<Mesh> AssetLoader::createSphereMesh(int segments, int rings) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    const float PI = glm::pi<float>();
    float radius = 0.5f;

    for (int r = 0; r <= rings; ++r) {
        float phi = static_cast<float>(r) / rings * PI; // [0, PI]
        float y = radius * std::cos(phi);

        for (int s = 0; s <= segments; ++s) {
            float theta = static_cast<float>(s) / segments * 2.0f * PI; // [0, 2PI]
            float x = radius * std::sin(phi) * std::cos(theta);
            float z = radius * std::sin(phi) * std::sin(theta);

            Vertex vertex;
            vertex.position = glm::vec3(x, y, z);
            vertex.normal = glm::normalize(glm::vec3(x, y, z)); // Normal is just normalized position for a sphere
            vertex.texCoords = glm::vec2(static_cast<float>(s) / segments, static_cast<float>(r) / rings);
            vertices.push_back(vertex);
        }
    }

    for (int r = 0; r < rings; ++r) {
        for (int s = 0; s < segments; ++s) {
            unsigned int p1 = r * (segments + 1) + s;
            unsigned int p2 = p1 + (segments + 1);
            unsigned int p3 = p2 + 1;
            unsigned int p4 = p1 + 1;

            // First triangle (p1, p2, p3)
            indices.push_back(p1);
            indices.push_back(p2);
            indices.push_back(p3);

            // Second triangle (p1, p3, p4)
            indices.push_back(p1);
            indices.push_back(p3);
            indices.push_back(p4);
        }
    }

    return std::make_unique<Mesh>(std::move(vertices), std::move(indices));
}


std::shared_ptr<Material> AssetLoader::createDefaultMaterial() {
    return std::make_shared<Material>(
        glm::vec3(0.1f, 0.1f, 0.1f), // Ambient
        glm::vec3(0.7f, 0.7f, 0.7f), // Diffuse
        glm::vec3(0.9f, 0.9f, 0.9f), // Specular
        32.0f,                       // Shininess
        AssetLoader::getTexture("assets/textures/default_diffuse.png")->ID // Use a default texture
    );
}

std::shared_ptr<Material> AssetLoader::createRedMaterial() {
    return std::make_shared<Material>(
        glm::vec3(0.1f, 0.0f, 0.0f), // Ambient
        glm::vec3(0.8f, 0.0f, 0.0f), // Diffuse
        glm::vec3(0.9f, 0.9f, 0.9f), // Specular
        32.0f
    );
}

std::shared_ptr<Material> AssetLoader::createBlueMaterial() {
    return std::make_shared<Material>(
        glm::vec3(0.0f, 0.0f, 0.1f), // Ambient
        glm::vec3(0.0f, 0.0f, 0.8f), // Diffuse
        glm::vec3(0.9f, 0.9f, 0.9f), // Specular
        32.0f
    );
}

std::shared_ptr<Texture> AssetLoader::getTexture(const QString& filePath) {
    if (s_textureCache.count(filePath)) {
        return s_textureCache[filePath];
    }

    // Create a new texture and store it in the cache
    std::shared_ptr<Texture> newTexture = std::make_shared<Texture>(filePath);
    s_textureCache[filePath] = newTexture;
    return newTexture;
}