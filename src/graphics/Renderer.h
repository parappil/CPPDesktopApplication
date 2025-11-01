#ifndef RENDERER_H
#define RENDERER_H

#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLContext>
#include <QDebug>
#include <memory>

#include "Shader.h"
#include "scene/Scene.h"
#include "common/gl_utils.h"

// The main rendering component, responsible for drawing the scene
class Renderer {
public:
    Renderer();
    ~Renderer();

    // Initialize renderer specific resources (shaders, etc.)
    void initialize();

    // Render the given scene
    void render(const Scene* scene);

    // Set the viewport (usually called on resize)
    void setViewport(int x, int y, int width, int height);

private:
    QOpenGLFunctions_3_3_Core* m_funcs; // Pointer to OpenGL functions
    std::unique_ptr<Shader> m_basicShader;

    // Light properties for the shader (can be moved to Scene/Light class)
    glm::vec3 m_lightDirection = glm::normalize(glm::vec3(-0.2f, -1.0f, -0.3f));
    glm::vec3 m_lightAmbient = glm::vec3(0.2f, 0.2f, 0.2f);
    glm::vec3 m_lightDiffuse = glm::vec3(0.5f, 0.5f, 0.5f);
    glm::vec3 m_lightSpecular = glm::vec3(1.0f, 1.0f, 1.0f);
};

#endif // RENDERER_H