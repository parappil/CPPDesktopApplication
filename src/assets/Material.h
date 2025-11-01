#ifndef MATERIAL_H
#define MATERIAL_H

#include "common/glm_includes.h"
#include <QString>

// Represents material properties for lighting and texturing
class Material {
public:
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess; // Exponent for specular highlight
    GLuint diffuseTextureID; // OpenGL texture ID, 0 if no texture
    bool hasDiffuseTexture;

    Material(const glm::vec3& ambient = glm::vec3(0.1f),
             const glm::vec3& diffuse = glm::vec3(0.5f),
             const glm::vec3& specular = glm::vec3(0.8f),
             float shininess = 32.0f,
             GLuint diffuseTexID = 0);
};

#endif // MATERIAL_H