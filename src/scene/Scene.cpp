#include "Scene.h"
#include <QDebug>

Scene::Scene()
    : m_camera(glm::vec3(0.0f, 0.0f, 3.0f)) // Initialize camera at (0,0,3) looking towards origin
{
    qDebug() << "Scene created.";
}

void Scene::addObject(std::unique_ptr<Object3D> obj) {
    qDebug() << "Adding object to scene:" << obj->name.c_str();
    m_objects.push_back(std::move(obj));
}

void Scene::removeObject(const std::string& name) {
    m_objects.erase(std::remove_if(m_objects.begin(), m_objects.end(),
                                   [&name](const std::unique_ptr<Object3D>& obj){ return obj->name == name; }),
                    m_objects.end());
    qDebug() << "Removed object from scene:" << name.c_str();
}

void Scene::update(float deltaTime) {
    // Future: Update animations, physics, etc.
    // For now, objects are static.
    Q_UNUSED(deltaTime); // Mark as unused if not used
}