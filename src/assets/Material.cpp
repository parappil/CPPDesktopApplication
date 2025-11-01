#include "Material.h"

Material::Material(const glm::vec3& ambient,
                   const glm::vec3& diffuse,
                   const glm::vec3& specular,
                   float shininess,
                   GLuint diffuseTexID)
    : ambient(ambient),
      diffuse(diffuse),
      specular(specular),
      shininess(shininess),
      diffuseTextureID(diffuseTexID),
      hasDiffuseTexture(diffuseTexID != 0)
{
}