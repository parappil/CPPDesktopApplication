#ifndef VERTEX_H
#define VERTEX_H

#include <glm/glm.hpp>

// Define a common vertex structure
struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoords;

    // Optional: equality for unique vertex checking
    bool operator==(const Vertex& other) const {
        return position == other.position && normal == other.normal && texCoords == other.texCoords;
    }
};

// Simple hash function for Vertex to use with std::unordered_map
// (Not strictly needed for this project but good practice for asset loading)
namespace std {
    template<> struct hash<Vertex> {
        size_t operator()(Vertex const& vertex) const {
            size_t h1 = hash<glm::vec3>()(vertex.position);
            size_t h2 = hash<glm::vec3>()(vertex.normal);
            size_t h3 = hash<glm::vec2>()(vertex.texCoords);
            // Combine hashes (simple example, better algorithms exist)
            return ((h1 ^ (h2 << 1)) >> 1) ^ (h3 << 1);
        }
    };

    // Provide hash for GLM types
    template<> struct hash<glm::vec3> {
        size_t operator()(glm::vec3 const& v) const {
            return hash<float>()(v.x) ^ (hash<float>()(v.y) << 1) ^ (hash<float>()(v.z) << 2);
        }
    };
    template<> struct hash<glm::vec2> {
        size_t operator()(glm::vec2 const& v) const {
            return hash<float>()(v.x) ^ (hash<float>()(v.y) << 1);
        }
    };
}


#endif // VERTEX_H