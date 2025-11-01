#include "Object3D.h"
#include <glm/gtx/rotate_vector.hpp>

Object3D::Object3D(const std::string& name, std::shared_ptr<Mesh> m, std::shared_ptr<Material> mat)
    : name(name), mesh(std::move(m)), material(std::move(mat)),
      m_position(0.0f), m_rotation(1.0f, 0.0f, 0.0f, 0.0f), m_scale(1.0f) // Identity quaternion
{
}

void Object3D::setPosition(const glm::vec3& pos) {
    m_position = pos;
}

void Object3D::setRotation(const glm::vec3& axis, float angle) {
    m_rotation = glm::angleAxis(glm::radians(angle), glm::normalize(axis));
}

void Object3D::setScale(const glm::vec3& scale) {
    m_scale = scale;
}

glm::mat4 Object3D::getModelMatrix() const {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, m_position);
    model *= glm::toMat4(m_rotation); // Apply rotation from quaternion
    model = glm::scale(model, m_scale);
    return model;
}