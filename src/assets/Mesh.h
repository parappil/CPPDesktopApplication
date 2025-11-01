#ifndef MESH_H
#define MESH_H

#include <QOpenGLFunctions_3_3_Core>
#include <vector>
#include <memory> // For std::unique_ptr
#include <QString>

#include "common/Vertex.h"
#include "common/glm_includes.h"
#include "common/gl_utils.h"

// Mesh class to store geometry and manage its OpenGL buffers (VAO, VBO, EBO)
class Mesh {
public:
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // OpenGL IDs
    GLuint VAO, VBO, EBO;

    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
    ~Mesh();

    // Sets up the mesh (generates and binds VAO, VBO, EBO, uploads data)
    void setupMesh();

    // Draw the mesh
    void draw() const;

private:
    QOpenGLFunctions_3_3_Core* m_funcs; // Pointer to OpenGL functions
    bool m_isSetup = false;
};

#endif // MESH_H