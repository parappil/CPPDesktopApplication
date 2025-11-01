#ifndef SHADER_H
#define SHADER_H

#include <QOpenGLFunctions_3_3_Core>
#include <QString>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include "common/glm_includes.h"
#include "common/gl_utils.h"

// Define a Shader class that can compile and use GLSL shaders
class Shader {
public:
    GLuint ID; // The shader program ID

    // Constructor reads and builds the shader
    Shader(const QString& vertexPath, const QString& fragmentPath);
    ~Shader();

    // Use/activate the shader
    void use() const;

    // Utility uniform functions
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    void setVec3(const std::string &name, const glm::vec3 &value) const;
    void setMat4(const std::string &name, const glm::mat4 &mat) const;

private:
    QOpenGLFunctions_3_3_Core* m_funcs; // Pointer to OpenGL functions

    // Utility function for checking shader compilation/linking errors.
    void checkCompileErrors(GLuint shader, std::string type) const;
};

#endif // SHADER_H