#ifndef OBJECT3D_H
#define OBJECT3D_H

#include "common/glm_includes.h"
#include <string>
#include <memory> // For std::shared_ptr

#include "assets/Mesh.h"
#include "assets/Material.h"

// Represents a 3D object instance in the scene
class Object3D {
public:
    std::string name;
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Material> material;

    Object3D(const std::string& name, std::shared_ptr<Mesh> m, std::shared_ptr<Material> mat);

    void setPosition(const glm::vec3& pos);
    void setRotation(const glm::vec3& axis, float angle); // Angle in degrees
    void setScale(const glm::vec3& scale);

    // Getters for properties
    glm::vec3 getPosition() const { return m_position; }
    glm::quat getRotation() const { return m_rotation; }
    glm::vec3 getScale() const { return m_scale; }

    // Computes and returns the model matrix
    glm::mat4 getModelMatrix() const;

private:
    glm::vec3 m_position;
    glm::quat m_rotation; // Using quaternions for rotations
    glm::vec3 m_scale;
};

#endif // OBJECT3D_H