#include "Shader.h"
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QCoreApplication>

Shader::Shader(const QString& vertexPath, const QString& fragmentPath)
    : m_funcs(nullptr) // Initialize to nullptr
{
    // Initialize OpenGL functions (important for QOpenGLFunctions_3_3_Core)
    // This assumes an OpenGL context is current when Shader is constructed
    // In Qt's QOpenGLWidget, the context is made current in initializeGL/paintGL.
    // If Shader objects are created *before* initializeGL, this might be an issue.
    // A safer approach is to pass QOpenGLFunctions_3_3_Core* to the constructor
    // or to initialize OpenGL functions once from the QOpenGLWidget context.
    // For this setup, we'll assume it's created when a context is active.
    m_funcs = QOpenGLContext::currentContext()->versionFunctions<QOpenGLFunctions_3_3_Core>();
    if (!m_funcs) {
        qCritical() << "Could not obtain OpenGL functions for Shader!";
        return;
    }
    m_funcs->initializeOpenGLFunctions();

    QString appDir = QCoreApplication::applicationDirPath();
    QString fullVertexPath = QDir::cleanPath(appDir + "/" + vertexPath);
    QString fullFragmentPath = QDir::cleanPath(appDir + "/" + fragmentPath);

    qDebug() << "Loading vertex shader:" << fullVertexPath;
    qDebug() << "Loading fragment shader:" << fullFragmentPath;

    // 1. Retrieve the vertex/fragment source code from filePath
    QString vertexCode;
    QString fragmentCode;
    QFile vShaderFile(fullVertexPath);
    QFile fShaderFile(fullFragmentPath);

    if (vShaderFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&vShaderFile);
        vertexCode = stream.readAll();
        vShaderFile.close();
    } else {
        qCritical() << "ERROR::SHADER::VERTEX::FILE_NOT_SUCCESFULLY_READ: " << vShaderFile.errorString();
        return;
    }

    if (fShaderFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&fShaderFile);
        fragmentCode = stream.readAll();
        fShaderFile.close();
    } else {
        qCritical() << "ERROR::SHADER::FRAGMENT::FILE_NOT_SUCCESFULLY_READ: " << fShaderFile.errorString();
        return;
    }

    const char* vShaderCode = vertexCode.toStdString().c_str();
    const char* fShaderCode = fragmentCode.toStdString().c_str();

    // 2. Compile shaders
    GLuint vertex, fragment;

    // Vertex shader
    vertex = m_funcs->glCreateShader(GL_VERTEX_SHADER);
    m_funcs->glShaderSource(vertex, 1, &vShaderCode, NULL);
    m_funcs->glCompileShader(vertex);
    checkCompileErrors(vertex, "VERTEX");

    // Fragment shader
    fragment = m_funcs->glCreateShader(GL_FRAGMENT_SHADER);
    m_funcs->glShaderSource(fragment, 1, &fShaderCode, NULL);
    m_funcs->glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");

    // Shader Program
    ID = m_funcs->glCreateProgram();
    m_funcs->glAttachShader(ID, vertex);
    m_funcs->glAttachShader(ID, fragment);
    m_funcs->glLinkProgram(ID);
    checkCompileErrors(ID, "PROGRAM");

    // Delete the shaders as they're linked into our program now and no longer necessary
    m_funcs->glDeleteShader(vertex);
    m_funcs->glDeleteShader(fragment);
}

Shader::~Shader() {
    if (ID) {
        m_funcs->glDeleteProgram(ID);
    }
}

void Shader::use() const {
    m_funcs->glUseProgram(ID);
}

void Shader::setBool(const std::string &name, bool value) const {
    m_funcs->glUniform1i(m_funcs->glGetUniformLocation(ID, name.c_str()), (int)value);
}

void Shader::setInt(const std::string &name, int value) const {
    m_funcs->glUniform1i(m_funcs->glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setFloat(const std::string &name, float value) const {
    m_funcs->glUniform1f(m_funcs->glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setVec3(const std::string &name, const glm::vec3 &value) const {
    m_funcs->glUniform3fv(m_funcs->glGetUniformLocation(ID, name.c_str()), 1, glm::value_ptr(value));
}

void Shader::setMat4(const std::string &name, const glm::mat4 &mat) const {
    m_funcs->glUniformMatrix4fv(m_funcs->glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::checkCompileErrors(GLuint shader, std::string type) const {
    GLint success;
    GLchar infoLog[1024];
    if (type != "PROGRAM") {
        m_funcs->glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            m_funcs->glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            qCritical() << "ERROR::SHADER_COMPILATION_ERROR of type: " << type.c_str() << "\n" << infoLog;
        }
    } else {
        m_funcs->glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            m_funcs->glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            qCritical() << "ERROR::PROGRAM_LINKING_ERROR of type: " << type.c_str() << "\n" << infoLog;
        }
    }
}