#include "Renderer.h"

Renderer::Renderer()
    : m_funcs(nullptr)
{
    m_funcs = QOpenGLContext::currentContext()->versionFunctions<QOpenGLFunctions_3_3_Core>();
    if (!m_funcs) {
        qCritical() << "Could not obtain OpenGL functions for Renderer!";
        return;
    }
    m_funcs->initializeOpenGLFunctions();
}

Renderer::~Renderer() {
    // Smart pointers handle destruction automatically
}

void Renderer::initialize() {
    qDebug() << "Renderer initializing...";
    // Load shaders
    m_basicShader = std::make_unique<Shader>("shaders/basic.vert", "shaders/basic.frag");
    if (m_basicShader->ID == 0) {
        qCritical() << "Failed to initialize basic shader!";
        // Handle error, maybe throw exception or set a flag
    }
    CHECK_GL_ERROR();
    qDebug() << "Renderer initialized.";
}

void Renderer::render(const Scene* scene) {
    if (!scene || !m_basicShader || m_basicShader->ID == 0) {
        qCritical() << "Cannot render: Scene or Shader not valid.";
        return;
    }

    m_basicShader->use();
    CHECK_GL_ERROR();

    // Set camera uniforms
    m_basicShader->setMat4("view", scene->getCamera()->getViewMatrix());
    m_basicShader->setMat4("projection", scene->getCamera()->getProjectionMatrix());
    m_basicShader->setVec3("viewPos", scene->getCamera()->position);
    CHECK_GL_ERROR();

    // Set light uniforms (directional light for simplicity)
    m_basicShader->setVec3("light.direction", m_lightDirection);
    m_basicShader->setVec3("light.ambient", m_lightAmbient);
    m_basicShader->setVec3("light.diffuse", m_lightDiffuse);
    m_basicShader->setVec3("light.specular", m_lightSpecular);
    CHECK_GL_ERROR();

    // Render each object in the scene
    for (const auto& obj : scene->getObjects()) {
        if (!obj->mesh || !obj->material) continue;

        m_basicShader->setMat4("model", obj->getModelMatrix());

        // Set material uniforms
        m_basicShader->setVec3("material.ambient", obj->material->ambient);
        m_basicShader->setVec3("material.diffuse", obj->material->diffuse);
        m_basicShader->setVec3("material.specular", obj->material->specular);
        m_basicShader->setFloat("material.shininess", obj->material->shininess);

        // Bind texture if present
        m_basicShader->setBool("material.hasTexture", obj->material->hasDiffuseTexture);
        if (obj->material->hasDiffuseTexture) {
            obj->material->bindDiffuseTexture(0); // Assuming method on Material
            // Need a Texture class with bind, or make Material hold std::shared_ptr<Texture>
            // Let's refactor Material to hold shared_ptr<Texture> and bind it there
            m_basicShader->setInt("material.diffuseTexture", 0); // Texture unit 0
            if (obj->material->diffuseTexture) {
                obj->material->diffuseTexture->bind(0);
            }
        }
        CHECK_GL_ERROR();

        obj->mesh->draw();
        CHECK_GL_ERROR();

        if (obj->material->hasDiffuseTexture && obj->material->diffuseTexture) {
            obj->material->diffuseTexture->unbind();
        }
    }
}

void Renderer::setViewport(int x, int y, int width, int height) {
    m_funcs->glViewport(x, y, width, height);
    CHECK_GL_ERROR();
}