#include "Mesh.h"
#include <QDebug>

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices)
    : vertices(std::move(vertices)), indices(std::move(indices)), VAO(0), VBO(0), EBO(0), m_funcs(nullptr)
{
    // Initialize OpenGL functions here. The context must be current when creating a Mesh.
    m_funcs = QOpenGLContext::currentContext()->versionFunctions<QOpenGLFunctions_3_3_Core>();
    if (!m_funcs) {
        qCritical() << "Could not obtain OpenGL functions for Mesh!";
        return;
    }
    m_funcs->initializeOpenGLFunctions();
}

Mesh::~Mesh() {
    if (m_isSetup) { // Only delete if buffers were actually generated
        m_funcs->glDeleteVertexArrays(1, &VAO);
        m_funcs->glDeleteBuffers(1, &VBO);
        m_funcs->glDeleteBuffers(1, &EBO);
        CHECK_GL_ERROR();
    }
}

void Mesh::setupMesh() {
    if (m_isSetup) {
        qWarning() << "Mesh already setup.";
        return;
    }

    if (!m_funcs) {
        qCritical() << "Cannot setup mesh: OpenGL functions not initialized.";
        return;
    }

    m_funcs->glGenVertexArrays(1, &VAO);
    m_funcs->glGenBuffers(1, &VBO);
    m_funcs->glGenBuffers(1, &EBO);

    m_funcs->glBindVertexArray(VAO);
    m_funcs->glBindBuffer(GL_ARRAY_BUFFER, VBO);

    m_funcs->glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    m_funcs->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    m_funcs->glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    // Vertex Positions
    m_funcs->glEnableVertexAttribArray(0);
    m_funcs->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    // Vertex Normals
    m_funcs->glEnableVertexAttribArray(1);
    m_funcs->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    // Vertex Texture Coords
    m_funcs->glEnableVertexAttribArray(2);
    m_funcs->glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));

    m_funcs->glBindVertexArray(0); // Unbind VAO

    m_isSetup = true;
    CHECK_GL_ERROR();
}

void Mesh::draw() const {
    if (!m_isSetup) {
        qWarning() << "Attempting to draw a mesh that hasn't been setup.";
        return;
    }
    if (!m_funcs) {
        qCritical() << "Cannot draw mesh: OpenGL functions not initialized.";
        return;
    }

    m_funcs->glBindVertexArray(VAO);
    m_funcs->glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
    m_funcs->glBindVertexArray(0); // Unbind VAO
    CHECK_GL_ERROR();
}