#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include <memory> // For std::unique_ptr
#include <string>
#include <algorithm> // For std::remove_if

#include "Object3D.h"
#include "Camera.h"

// Manages all objects and the camera in the 3D world
class Scene {
public:
    Scene();

    void addObject(std::unique_ptr<Object3D> obj);
    void removeObject(const std::string& name);

    Camera* getCamera() { return &m_camera; }
    const std::vector<std::unique_ptr<Object3D>>& getObjects() const { return m_objects; }

    void update(float deltaTime); // For any scene-level updates

private:
    std::vector<std::unique_ptr<Object3D>> m_objects;
    Camera m_camera;
};

#endif // SCENE_H