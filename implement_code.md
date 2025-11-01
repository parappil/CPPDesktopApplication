```
1. `CMakeLists.txt`
```cmake
cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

project(Basic3DViewer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)

# Find Qt6
find_package(Qt6 COMPONENTS Widgets OpenGL REQUIRED)

# Find OpenGL
# Qt6's QOpenGLWidget handles context creation, we'll use QOpenGLFunctions_3_3_Core
# so direct find_package(OpenGL) might not be strictly necessary for headers/libs
# but good practice for completeness if not using QOpenGLFunctions exclusively.
# For macOS, standard OpenGL headers are usually found.
find_package(OpenGL REQUIRED)

# Find GLM (assuming it's installed or available via system paths)
# For simplicity, assuming GLM is either installed or included as a subdirectory.
# If GLM is not found, you might need to specify its path or add it as a submodule.
# For this example, we assume GLM is installed and discoverable.
# Alternatively, one could use FetchContent or add GLM as a local dependency.
# For simplicity, let's assume system-wide GLM or manual installation in a standard path.
# If GLM is not found, CMake will error.
# You might need to set CMAKE_PREFIX_PATH to GLM's install directory.
# Example: -DCMAKE_PREFIX_PATH="/usr/local/opt/glm" when configuring CMake
# If GLM is not found automatically, you can manually add its include directory:
# include_directories(/path/to/glm)
# For now, let's try a simple find_package, which might not exist for GLM on all systems.
# A common way to use GLM without a find_package is to simply add its include directory.
# Let's define a variable for GLM_INCLUDE_DIR that can be overridden by user or set to a common path.
set(GLM_INCLUDE_DIR "" CACHE PATH "Path to GLM include directory")
if(NOT GLM_INCLUDE_DIR)
    # Try common install locations or rely on system includes
    find_path(GLM_INCLUDE_DIR glm/glm.hpp
        HINTS
            /usr/local/include
            /opt/homebrew/include
            /usr/include
            ENV GLM_DIR
        DOC "Path to GLM include directory"
    )
endif()

if(NOT GLM_INCLUDE_DIR)
    message(FATAL_ERROR "GLM include directory not found. Please set GLM_INCLUDE_DIR or install GLM.")
else()
    include_directories(${GLM_INCLUDE_DIR})
    message(STATUS "Found GLM headers at: ${GLM_INCLUDE_DIR}")
endif()


# Define source files
set(SOURCE_FILES
    src/main.cpp
    src/ui/MainWindow.cpp
    src/ui/OpenGLView.cpp
    src/input/InputController.cpp
    src/scene/Camera.cpp
    src/scene/Object3D.cpp
    src/scene/Scene.cpp
    src/assets/AssetLoader.cpp
    src/assets/Mesh.cpp
    src/assets/Material.cpp
    src/assets/Texture.cpp
    src/graphics/Renderer.cpp
    src/graphics/Shader.cpp
)

# Define header files (for moc processing)
set(HEADER_FILES
    src/ui/MainWindow.h
    src/ui/OpenGLView.h
    src/input/InputController.h
    src/scene/Camera.h
    src/scene/Object3D.h
    src/scene/Scene.h
    src/assets/AssetLoader.h
    src/assets/Mesh.h
    src/assets/Material.h
    src/assets/Texture.h
    src/graphics/Renderer.h
    src/graphics/Shader.h
    src/common/Vertex.h # Included here for completeness although it's a struct
    src/common/gl_utils.h # Included here for completeness although it's a header only utility
    src/common/glm_includes.h # Included here for completeness although it's a header only utility
)

# Shader files (treated as sources for embedding or copying)
# For simplicity, we'll configure these to be copied to the build directory.
# In a real app, you might embed them or use a resource system.
set(SHADER_FILES
    shaders/basic.vert
    shaders/basic.frag
)

# Asset files (for textures)
set(ASSET_FILES
    assets/textures/default_diffuse.png
)

# Create an executable
add_executable(${PROJECT_NAME} ${SOURCE_FILES} ${HEADER_FILES} ${SHADER_FILES} ${ASSET_FILES})

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt::Widgets
    Qt::OpenGLWidgets
    Qt::OpenGL
    OpenGL::GL
)

# Add post-build commands to copy shaders and assets to the executable directory
# This ensures the application can find them at runtime.
# This assumes a typical macOS app bundle structure or direct executable path.
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/shaders/basic.vert $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders/basic.vert
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/shaders/basic.frag $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders/basic.frag
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets/textures
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/assets/textures/default_diffuse.png $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets/textures/default_diffuse.png
    COMMENT "Copying shaders and assets to build directory"
)
```

**2. `src/main.cpp`**
```cpp
#include <QApplication>
#include "ui/MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // Set OpenGL format for macOS
    // Request a 3.3 core profile
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);

    MainWindow w;
    w.show();

    return a.exec();
}

```

**3. `src/common/gl_utils.h`**
```cpp
#ifndef GL_UTILS_H
#define GL_UTILS_H

#include <QOpenGLFunctions_3_3_Core>
#include <QDebug> // For qDebug

// A simple OpenGL error checking macro
// Use in debug builds, disable in release for performance
#if defined(QT_DEBUG)
#define CHECK_GL_ERROR() \
    do { \
        GLenum err; \
        while ((err = glGetError()) != GL_NO_ERROR) { \
            qCritical() << "OpenGL Error:" << err << "at" << __FILE__ << ":" << __LINE__; \
        } \
    } while (0)
#else
#define CHECK_GL_ERROR() do {} while (0)
#endif // QT_DEBUG

#endif // GL_UTILS_H

```

**4. `src/common/glm_includes.h`**
```cpp
#ifndef GLM_INCLUDES_H
#define GLM_INCLUDES_H

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE // For consistency, though OpenGL typically uses -1 to 1

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

#endif // GLM_INCLUDES_H
```

**5. `src/common/Vertex.h`**
```cpp
#ifndef VERTEX_H
#define VERTEX_H

#include <glm/glm.hpp>

// Define a common vertex structure
struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoords;

    // Optional: equality for unique vertex checking
    bool operator==(const Vertex& other) const {
        return position == other.position && normal == other.normal && texCoords == other.texCoords;
    }
};

// Simple hash function for Vertex to use with std::unordered_map
// (Not strictly needed for this project but good practice for asset loading)
namespace std {
    template<> struct hash<Vertex> {
        size_t operator()(Vertex const& vertex) const {
            size_t h1 = hash<glm::vec3>()(vertex.position);
            size_t h2 = hash<glm::vec3>()(vertex.normal);
            size_t h3 = hash<glm::vec2>()(vertex.texCoords);
            // Combine hashes (simple example, better algorithms exist)
            return ((h1 ^ (h2 << 1)) >> 1) ^ (h3 << 1);
        }
    };

    // Provide hash for GLM types
    template<> struct hash<glm::vec3> {
        size_t operator()(glm::vec3 const& v) const {
            return hash<float>()(v.x) ^ (hash<float>()(v.y) << 1) ^ (hash<float>()(v.z) << 2);
        }
    };
    template<> struct hash<glm::vec2> {
        size_t operator()(glm::vec2 const& v) const {
            return hash<float>()(v.x) ^ (hash<float>()(v.y) << 1);
        }
    };
}


#endif // VERTEX_H

```

**6. `shaders/basic.vert`**
```glsl
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} vs_out;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vs_out.FragPos = vec3(model * vec4(aPos, 1.0));
    vs_out.Normal = mat3(transpose(inverse(model))) * aNormal; // Normal matrix
    vs_out.TexCoords = aTexCoords;
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}

```

**7. `shaders/basic.frag`**
```glsl
#version 330 core
out vec4 FragColor;

in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} fs_in;

// Material properties
struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
    sampler2D diffuseTexture; // Optional texture
    bool hasTexture;
};
uniform Material material;

// Light properties (simple directional light for now)
struct Light {
    vec3 direction; // For directional light
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};
uniform Light light;

uniform vec3 viewPos; // Camera position

void main()
{
    // Ambient
    vec3 ambient = light.ambient * material.ambient;

    // Diffuse
    vec3 norm = normalize(fs_in.Normal);
    vec3 lightDir = normalize(-light.direction); // Directional light from light.direction
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * (material.hasTexture ? texture(material.diffuseTexture, fs_in.TexCoords).rgb : material.diffuse) * diff;

    // Specular
    vec3 viewDir = normalize(viewPos - fs_in.FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = light.specular * material.specular * spec;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}
```

**8. `src/graphics/Shader.h`**
```cpp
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

```

**9. `src/graphics/Shader.cpp`**
```cpp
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

```

**10. `src/assets/Mesh.h`**
```cpp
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
```

**11. `src/assets/Mesh.cpp`**
```cpp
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

```

**12. `src/assets/Material.h`**
```cpp
#ifndef MATERIAL_H
#define MATERIAL_H

#include "common/glm_includes.h"
#include <QString>

// Represents material properties for lighting and texturing
class Material {
public:
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess; // Exponent for specular highlight
    GLuint diffuseTextureID; // OpenGL texture ID, 0 if no texture
    bool hasDiffuseTexture;

    Material(const glm::vec3& ambient = glm::vec3(0.1f),
             const glm::vec3& diffuse = glm::vec3(0.5f),
             const glm::vec3& specular = glm::vec3(0.8f),
             float shininess = 32.0f,
             GLuint diffuseTexID = 0);
};

#endif // MATERIAL_H
```

**13. `src/assets/Material.cpp`**
```cpp
#include "Material.h"

Material::Material(const glm::vec3& ambient,
                   const glm::vec3& diffuse,
                   const glm::vec3& specular,
                   float shininess,
                   GLuint diffuseTexID)
    : ambient(ambient),
      diffuse(diffuse),
      specular(specular),
      shininess(shininess),
      diffuseTextureID(diffuseTexID),
      hasDiffuseTexture(diffuseTexID != 0)
{
}

```

**14. `src/assets/Texture.h`**
```cpp
#ifndef TEXTURE_H
#define TEXTURE_H

#include <QOpenGLFunctions_3_3_Core>
#include <QString>
#include <QImage>
#include <QDebug>
#include <QDir>
#include <QCoreApplication>

#include "common/gl_utils.h"

// Manages OpenGL texture objects
class Texture {
public:
    GLuint ID; // OpenGL texture ID

    Texture(const QString& filePath, bool generateMipmaps = true);
    ~Texture();

    void bind(GLuint textureUnit = 0) const;
    void unbind() const;

private:
    QOpenGLFunctions_3_3_Core* m_funcs; // Pointer to OpenGL functions
    bool m_isLoaded = false;

    // Helper to load a 1x1 white pixel texture if file loading fails
    void loadDefaultWhiteTexture();
};

#endif // TEXTURE_H
```

**15. `src/assets/Texture.cpp`**
```cpp
#include "Texture.h"

Texture::Texture(const QString& filePath, bool generateMipmaps)
    : ID(0), m_funcs(nullptr)
{
    m_funcs = QOpenGLContext::currentContext()->versionFunctions<QOpenGLFunctions_3_3_Core>();
    if (!m_funcs) {
        qCritical() << "Could not obtain OpenGL functions for Texture!";
        return;
    }
    m_funcs->initializeOpenGLFunctions();

    m_funcs->glGenTextures(1, &ID);
    if (ID == 0) {
        qCritical() << "Failed to generate OpenGL texture ID!";
        return;
    }

    m_funcs->glBindTexture(GL_TEXTURE_2D, ID);
    CHECK_GL_ERROR();

    // Set texture wrapping parameters
    m_funcs->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    m_funcs->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // Set texture filtering parameters
    m_funcs->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, generateMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    m_funcs->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    CHECK_GL_ERROR();

    QString appDir = QCoreApplication::applicationDirPath();
    QString fullPath = QDir::cleanPath(appDir + "/" + filePath);
    qDebug() << "Loading texture:" << fullPath;

    QImage image;
    if (image.load(fullPath)) {
        image = image.convertToFormat(QImage::Format_RGBA8888); // Ensure consistent format
        // Flip image vertically (OpenGL expects origin at bottom-left)
        image = image.mirrored();

        m_funcs->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.width(), image.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, image.bits());
        CHECK_GL_ERROR();

        if (generateMipmaps) {
            m_funcs->glGenerateMipmap(GL_TEXTURE_2D);
            CHECK_GL_ERROR();
        }
        m_isLoaded = true;
        qDebug() << "Texture loaded successfully:" << filePath;
    } else {
        qWarning() << "Failed to load texture file:" << fullPath << ". Loading default white texture.";
        loadDefaultWhiteTexture(); // Fallback
    }

    m_funcs->glBindTexture(GL_TEXTURE_2D, 0); // Unbind texture
    CHECK_GL_ERROR();
}

Texture::~Texture() {
    if (ID && m_isLoaded) { // Only delete if texture was successfully loaded
        m_funcs->glDeleteTextures(1, &ID);
        CHECK_GL_ERROR();
    }
}

void Texture::bind(GLuint textureUnit) const {
    if (!m_isLoaded) {
        qWarning() << "Attempting to bind an unloaded texture.";
        return;
    }
    m_funcs->glActiveTexture(GL_TEXTURE0 + textureUnit);
    m_funcs->glBindTexture(GL_TEXTURE_2D, ID);
    CHECK_GL_ERROR();
}

void Texture::unbind() const {
    m_funcs->glBindTexture(GL_TEXTURE_2D, 0);
    CHECK_GL_ERROR();
}

void Texture::loadDefaultWhiteTexture() {
    if (!m_funcs) {
        qCritical() << "Cannot load default texture: OpenGL functions not initialized.";
        return;
    }
    if (ID == 0) { // If ID was not generated initially
        m_funcs->glGenTextures(1, &ID);
        if (ID == 0) {
            qCritical() << "Failed to generate OpenGL texture ID for default texture!";
            return;
        }
    }

    m_funcs->glBindTexture(GL_TEXTURE_2D, ID);
    CHECK_GL_ERROR();

    // 1x1 white pixel
    unsigned char whitePixel[] = { 255, 255, 255, 255 };
    m_funcs->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, whitePixel);
    CHECK_GL_ERROR();

    m_funcs->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    m_funcs->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    m_funcs->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    m_funcs->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    CHECK_GL_ERROR();

    m_isLoaded = true;
    qDebug() << "Default white texture loaded.";

    m_funcs->glBindTexture(GL_TEXTURE_2D, 0); // Unbind texture
    CHECK_GL_ERROR();
}
```

**16. `src/assets/AssetLoader.h`**
```cpp
#ifndef ASSETLOADER_H
#define ASSETLOADER_H

#include <memory>
#include <map>
#include <vector>
#include <QString>
#include <QDebug>

#include "Mesh.h"
#include "Material.h"
#include "Texture.h"

// Static utility class for loading/generating assets
class AssetLoader {
public:
    // Generate primitive meshes
    static std::unique_ptr<Mesh> createCubeMesh();
    static std::unique_ptr<Mesh> createSphereMesh(int segments = 20, int rings = 20);

    // Create default materials
    static std::shared_ptr<Material> createDefaultMaterial();
    static std::shared_ptr<Material> createRedMaterial();
    static std::shared_ptr<Material> createBlueMaterial();

    // Texture loading (caches textures to avoid re-loading)
    static std::shared_ptr<Texture> getTexture(const QString& filePath);

private:
    AssetLoader() = delete; // Static class, no instantiation
    static std::map<QString, std::shared_ptr<Texture>> s_textureCache;
};

#endif // ASSETLOADER_H
```

**17. `src/assets/AssetLoader.cpp`**
```cpp
#include "AssetLoader.h"
#include <cmath> // For sphere generation

std::map<QString, std::shared_ptr<Texture>> AssetLoader::s_textureCache;

std::unique_ptr<Mesh> AssetLoader::createCubeMesh() {
    std::vector<Vertex> vertices = {
        // positions          // normals           // texture coords
        // Back face
        {{-0.5f, -0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.0f,  0.0f, -1.0f}, {0.0f, 1.0f}},

        // Front face
        {{-0.5f, -0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}},

        // Left face
        {{-0.5f,  0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}},
        {{-0.5f,  0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},

        // Right face
        {{ 0.5f,  0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
        {{ 0.5f,  0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}},
        {{ 0.5f, -0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}},

        // Bottom face
        {{-0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}},
        {{ 0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 1.0f}},
        {{ 0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}},

        // Top face
        {{-0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}},
        {{-0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 0.0f}}
    };

    std::vector<unsigned int> indices(vertices.size());
    std::iota(indices.begin(), indices.end(), 0); // Fill with 0, 1, 2, ...

    return std::make_unique<Mesh>(std::move(vertices), std::move(indices));
}

std::unique_ptr<Mesh> AssetLoader::createSphereMesh(int segments, int rings) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    const float PI = glm::pi<float>();
    float radius = 0.5f;

    for (int r = 0; r <= rings; ++r) {
        float phi = static_cast<float>(r) / rings * PI; // [0, PI]
        float y = radius * std::cos(phi);

        for (int s = 0; s <= segments; ++s) {
            float theta = static_cast<float>(s) / segments * 2.0f * PI; // [0, 2PI]
            float x = radius * std::sin(phi) * std::cos(theta);
            float z = radius * std::sin(phi) * std::sin(theta);

            Vertex vertex;
            vertex.position = glm::vec3(x, y, z);
            vertex.normal = glm::normalize(glm::vec3(x, y, z)); // Normal is just normalized position for a sphere
            vertex.texCoords = glm::vec2(static_cast<float>(s) / segments, static_cast<float>(r) / rings);
            vertices.push_back(vertex);
        }
    }

    for (int r = 0; r < rings; ++r) {
        for (int s = 0; s < segments; ++s) {
            unsigned int p1 = r * (segments + 1) + s;
            unsigned int p2 = p1 + (segments + 1);
            unsigned int p3 = p2 + 1;
            unsigned int p4 = p1 + 1;

            // First triangle (p1, p2, p3)
            indices.push_back(p1);
            indices.push_back(p2);
            indices.push_back(p3);

            // Second triangle (p1, p3, p4)
            indices.push_back(p1);
            indices.push_back(p3);
            indices.push_back(p4);
        }
    }

    return std::make_unique<Mesh>(std::move(vertices), std::move(indices));
}


std::shared_ptr<Material> AssetLoader::createDefaultMaterial() {
    return std::make_shared<Material>(
        glm::vec3(0.1f, 0.1f, 0.1f), // Ambient
        glm::vec3(0.7f, 0.7f, 0.7f), // Diffuse
        glm::vec3(0.9f, 0.9f, 0.9f), // Specular
        32.0f,                       // Shininess
        AssetLoader::getTexture("assets/textures/default_diffuse.png")->ID // Use a default texture
    );
}

std::shared_ptr<Material> AssetLoader::createRedMaterial() {
    return std::make_shared<Material>(
        glm::vec3(0.1f, 0.0f, 0.0f), // Ambient
        glm::vec3(0.8f, 0.0f, 0.0f), // Diffuse
        glm::vec3(0.9f, 0.9f, 0.9f), // Specular
        32.0f
    );
}

std::shared_ptr<Material> AssetLoader::createBlueMaterial() {
    return std::make_shared<Material>(
        glm::vec3(0.0f, 0.0f, 0.1f), // Ambient
        glm::vec3(0.0f, 0.0f, 0.8f), // Diffuse
        glm::vec3(0.9f, 0.9f, 0.9f), // Specular
        32.0f
    );
}

std::shared_ptr<Texture> AssetLoader::getTexture(const QString& filePath) {
    if (s_textureCache.count(filePath)) {
        return s_textureCache[filePath];
    }

    // Create a new texture and store it in the cache
    std::shared_ptr<Texture> newTexture = std::make_shared<Texture>(filePath);
    s_textureCache[filePath] = newTexture;
    return newTexture;
}

```

**18. `src/scene/Object3D.h`**
```cpp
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
```

**19. `src/scene/Object3D.cpp`**
```cpp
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

```

**20. `src/scene/Camera.h`**
```cpp
#ifndef CAMERA_H
#define CAMERA_H

#include "common/glm_includes.h"

// Defines a simple Camera class for handling view and projection transformations
class Camera {
public:
    // Defines several possible options for camera movement. Used as abstraction to stay away from window-system specific input methods
    enum class Movement {
        FORWARD,
        BACKWARD,
        LEFT,
        RIGHT,
        UP,
        DOWN
    };

    // Camera Attributes
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 worldUp;

    // Euler Angles
    float yaw;
    float pitch;

    // Camera options
    float movementSpeed;
    float mouseSensitivity;
    float fov; // Field of View
    float nearPlane;
    float farPlane;
    float aspectRatio; // Set by viewport resize

    Camera(glm::vec3 pos = glm::vec3(0.0f, 0.0f, 3.0f),
           glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f),
           float yaw = -90.0f, float pitch = 0.0f);

    // Returns the view matrix calculated using Euler Angles and the LookAt Matrix
    glm::mat4 getViewMatrix() const;
    // Returns the projection matrix
    glm::mat4 getProjectionMatrix() const;

    // Processes input received from any keyboard-like input system. Accepts input parameter in the form of camera defined ENUM (to abstract it from windowing systems)
    void processKeyboard(Movement direction, float deltaTime);

    // Processes input received from a mouse input system. Expects the offset value in both the x and y direction.
    void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);

    // Processes input received from a mouse scroll-wheel event. Only requires input on the vertical wheel-axis
    void processMouseScroll(float yoffset);

    // Update aspect ratio when viewport changes
    void setAspectRatio(float ratio);

private:
    // Calculates the front vector from the Camera's (updated) Euler Angles
    void updateCameraVectors();
};

#endif // CAMERA_H
```

**21. `src/scene/Camera.cpp`**
```cpp
#include "Camera.h"
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/euler_angles.hpp>

// Default camera values
const float YAW         = -90.0f;
const float PITCH       =  0.0f;
const float SPEED       =  2.5f;
const float SENSITIVITY =  0.1f;
const float FOV         =  45.0f;
const float NEAR_PLANE  =  0.1f;
const float FAR_PLANE   =  100.0f;

Camera::Camera(glm::vec3 pos, glm::vec3 worldUp, float yaw, float pitch)
    : front(glm::vec3(0.0f, 0.0f, -1.0f)),
      movementSpeed(SPEED),
      mouseSensitivity(SENSITIVITY),
      fov(FOV),
      nearPlane(NEAR_PLANE),
      farPlane(FAR_PLANE),
      aspectRatio(1.0f) // Default, should be set by viewport
{
    position = pos;
    this->worldUp = worldUp;
    this->yaw = yaw;
    this->pitch = pitch;
    updateCameraVectors();
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(position, position + front, up);
}

glm::mat4 Camera::getProjectionMatrix() const {
    return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

void Camera::processKeyboard(Movement direction, float deltaTime) {
    float velocity = movementSpeed * deltaTime;
    if (direction == Movement::FORWARD)
        position += front * velocity;
    if (direction == Movement::BACKWARD)
        position -= front * velocity;
    if (direction == Movement::LEFT)
        position -= right * velocity;
    if (direction == Movement::RIGHT)
        position += right * velocity;
    if (direction == Movement::UP)
        position += worldUp * velocity;
    if (direction == Movement::DOWN)
        position -= worldUp * velocity;
}

void Camera::processMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= mouseSensitivity;
    yoffset *= mouseSensitivity;

    yaw   += xoffset;
    pitch += yoffset;

    // Make sure that when pitch is out of bounds, screen doesn't get flipped
    if (constrainPitch) {
        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;
    }

    // Update Front, Right and Up Vectors using the updated Euler angles
    updateCameraVectors();
}

void Camera::processMouseScroll(float yoffset) {
    fov -= (float)yoffset;
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 45.0f) // Keep it reasonable
        fov = 45.0f;
}

void Camera::setAspectRatio(float ratio) {
    aspectRatio = ratio;
}

void Camera::updateCameraVectors() {
    // Calculate the new Front vector
    glm::vec3 newFront;
    newFront.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    newFront.y = std::sin(glm::radians(pitch));
    newFront.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    front = glm::normalize(newFront);
    // Also re-calculate the Right and Up vector
    right = glm::normalize(glm::cross(front, worldUp));  // Normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
    up    = glm::normalize(glm::cross(right, front));
}

```

**22. `src/scene/Scene.h`**
```cpp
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
```

**23. `src/scene/Scene.cpp`**
```cpp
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

```

**24. `src/graphics/Renderer.h`**
```cpp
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
```

**25. `src/graphics/Renderer.cpp`**
```cpp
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

```
**Correction for `Renderer.cpp` and `Material.h`**:
The `Material` class currently holds `GLuint diffuseTextureID`. It should hold a `std::shared_ptr<Texture>` instead to manage the actual `Texture` object and its `bind/unbind` methods.

**Revised `src/assets/Material.h`**
```cpp
#ifndef MATERIAL_H
#define MATERIAL_H

#include "common/glm_includes.h"
#include <QString>
#include <memory> // For std::shared_ptr
#include "Texture.h" // Include Texture header

// Represents material properties for lighting and texturing
class Material {
public:
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess; // Exponent for specular highlight
    std::shared_ptr<Texture> diffuseTexture; // Shared pointer to a Texture object
    bool hasDiffuseTexture;

    Material(const glm::vec3& ambient = glm::vec3(0.1f),
             const glm::vec3& diffuse = glm::vec3(0.5f),
             const glm::vec3& specular = glm::vec3(0.8f),
             float shininess = 32.0f,
             std::shared_ptr<Texture> diffuseTex = nullptr); // Now takes a shared_ptr
};

#endif // MATERIAL_H
```

**Revised `src/assets/Material.cpp`**
```cpp
#include "Material.h"

Material::Material(const glm::vec3& ambient,
                   const glm::vec3& diffuse,
                   const glm::vec3& specular,
                   float shininess,
                   std::shared_ptr<Texture> diffuseTex) // Now takes a shared_ptr
    : ambient(ambient),
      diffuse(diffuse),
      specular(specular),
      shininess(shininess),
      diffuseTexture(std::move(diffuseTex)), // Move the shared_ptr
      hasDiffuseTexture(this->diffuseTexture != nullptr)
{
}
```

**Revised `src/assets/AssetLoader.cpp` (specifically `createDefaultMaterial`)**
```cpp
// ... existing code ...

std::shared_ptr<Material> AssetLoader::createDefaultMaterial() {
    return std::make_shared<Material>(
        glm::vec3(0.1f, 0.1f, 0.1f), // Ambient
        glm::vec3(0.7f, 0.7f, 0.7f), // Diffuse
        glm::vec3(0.9f, 0.9f, 0.9f), // Specular
        32.0f,                       // Shininess
        AssetLoader::getTexture("assets/textures/default_diffuse.png") // Pass shared_ptr
    );
}

// ... existing code ...
```

**Revised `src/graphics/Renderer.cpp` (for texture binding)**
```cpp
#include "Renderer.h"

// ... existing Renderer() and ~Renderer() ...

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
        m_basicShader->setVec3("material.specular", obj->material->specular);
        m_basicShader->setFloat("material.shininess", obj->material->shininess);

        // Bind texture if present, otherwise pass diffuse color directly
        bool hasTexture = obj->material->hasDiffuseTexture && obj->material->diffuseTexture != nullptr;
        m_basicShader->setBool("material.hasTexture", hasTexture);

        if (hasTexture) {
            obj->material->diffuseTexture->bind(0); // Bind to texture unit 0
            m_basicShader->setInt("material.diffuseTexture", 0); // Tell shader it's texture unit 0
        } else {
            m_basicShader->setVec3("material.diffuse", obj->material->diffuse);
        }
        CHECK_GL_ERROR();

        obj->mesh->draw();
        CHECK_GL_ERROR();

        if (hasTexture) {
            obj->material->diffuseTexture->unbind(); // Unbind after drawing
        }
    }
}

// ... existing setViewport ...
```

**26. `src/input/InputController.h`**
```cpp
#ifndef INPUTCONTROLLER_H
#define INPUTCONTROLLER_H

#include <QObject>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPoint>
#include <QTime>
#include <QSet> // For tracking pressed keys

#include "scene/Camera.h"

// Translates raw input events into camera/scene actions
class InputController : public QObject {
    Q_OBJECT
public:
    explicit InputController(QObject *parent = nullptr);

    void setCamera(Camera* camera);

    // Call this periodically to update camera based on held keys
    void update(float deltaTime);

signals:
    // No signals emitted, it directly updates the camera

public slots:
    void handleMousePress(QMouseEvent* event);
    void handleMouseRelease(QMouseEvent* event);
    void handleMouseMove(QMouseEvent* event);
    void handleKeyPress(QKeyEvent* event);
    void handleKeyRelease(QKeyEvent* event);

private:
    Camera* m_camera = nullptr;
    QPoint m_lastMousePos;
    bool m_firstMouse = true;
    bool m_rightMousePressed = false; // For camera look

    QSet<int> m_pressedKeys; // To track currently pressed keys for continuous movement
};

#endif // INPUTCONTROLLER_H
```

**27. `src/input/InputController.cpp`**
```cpp
#include "InputController.h"
#include <QDebug>

InputController::InputController(QObject *parent)
    : QObject(parent)
{
}

void InputController::setCamera(Camera* camera) {
    m_camera = camera;
}

void InputController::update(float deltaTime) {
    if (!m_camera) return;

    // Handle continuous key presses
    if (m_pressedKeys.contains(Qt::Key_W)) {
        m_camera->processKeyboard(Camera::Movement::FORWARD, deltaTime);
    }
    if (m_pressedKeys.contains(Qt::Key_S)) {
        m_camera->processKeyboard(Camera::Movement::BACKWARD, deltaTime);
    }
    if (m_pressedKeys.contains(Qt::Key_A)) {
        m_camera->processKeyboard(Camera::Movement::LEFT, deltaTime);
    }
    if (m_pressedKeys.contains(Qt::Key_D)) {
        m_camera->processKeyboard(Camera::Movement::RIGHT, deltaTime);
    }
    if (m_pressedKeys.contains(Qt::Key_Space)) {
        m_camera->processKeyboard(Camera::Movement::UP, deltaTime);
    }
    if (m_pressedKeys.contains(Qt::Key_Control)) {
        m_camera->processKeyboard(Camera::Movement::DOWN, deltaTime);
    }
}

void InputController::handleMousePress(QMouseEvent* event) {
    if (event->button() == Qt::RightButton) {
        m_rightMousePressed = true;
        m_firstMouse = true; // Reset first mouse flag when right-clicking to avoid jumps
    }
}

void InputController::handleMouseRelease(QMouseEvent* event) {
    if (event->button() == Qt::RightButton) {
        m_rightMousePressed = false;
    }
}

void InputController::handleMouseMove(QMouseEvent* event) {
    if (!m_camera || !m_rightMousePressed) return;

    if (m_firstMouse) {
        m_lastMousePos = event->pos();
        m_firstMouse = false;
    }

    float xoffset = event->x() - m_lastMousePos.x();
    float yoffset = m_lastMousePos.y() - event->y(); // Reversed since y-coordinates go from bottom to top

    m_lastMousePos = event->pos();
    m_camera->processMouseMovement(xoffset, yoffset);
}

void InputController::handleKeyPress(QKeyEvent* event) {
    // Only track repeat events for camera movement, but allow single press actions.
    if (!event->isAutoRepeat()) {
        m_pressedKeys.insert(event->key());
    }
}

void InputController::handleKeyRelease(QKeyEvent* event) {
    if (!event->isAutoRepeat()) {
        m_pressedKeys.remove(event->key());
    }
}

```

**28. `src/ui/OpenGLView.h`**
```cpp
#ifndef OPENGLVIEW_H
#define OPENGLVIEW_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QTimer>
#include <QElapsedTimer>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QDebug>
#include <memory> // For smart pointers

#include "scene/Scene.h"
#include "graphics/Renderer.h"
#include "input/InputController.h"
#include "assets/AssetLoader.h"

// Custom QOpenGLWidget for 3D rendering
class OpenGLView : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core {
    Q_OBJECT
public:
    explicit OpenGLView(QWidget *parent = nullptr);
    ~OpenGLView();

signals:
    // Signals for InputController
    void mouseMoved(QMouseEvent* event);
    void mousePressed(QMouseEvent* event);
    void mouseReleased(QMouseEvent* event);
    void keyPressed(QKeyEvent* event);
    void keyReleased(QKeyEvent* event);
    void wheelScrolled(QWheelEvent* event);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private slots:
    void onUpdate();

private:
    std::unique_ptr<Scene> m_scene;
    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<InputController> m_inputController;
    QTimer m_updateTimer;
    QElapsedTimer m_elapsedTimer;
    float m_deltaTime = 0.0f;
    qint64 m_lastFrameTime = 0;

    void setupScene();
};

#endif // OPENGLVIEW_H
```

**29. `src/ui/OpenGLView.cpp`**
```cpp
#include "OpenGLView.h"
#include <QCursor>

OpenGLView::OpenGLView(QWidget *parent)
    : QOpenGLWidget(parent)
{
    // Enable mouse tracking to get mouseMoveEvent even without button pressed
    setMouseTracking(true);
    // Grab focus for keyboard events
    setFocusPolicy(Qt::StrongFocus);

    // Setup update timer for continuous rendering and input processing
    m_updateTimer.setInterval(16); // ~60 FPS (1000ms / 60 frames = 16.6ms)
    connect(&m_updateTimer, &QTimer::timeout, this, &OpenGLView::onUpdate);
    m_updateTimer.start();

    m_elapsedTimer.start(); // Start elapsed timer for delta time calculation
}

OpenGLView::~OpenGLView() {
    // Ensure OpenGL resources are cleaned up
    // makeCurrent() is needed if operations are performed outside paintGL/initializeGL/resizeGL
    makeCurrent();
    m_renderer.reset(); // Destroys renderer, which then destroys shaders etc.
    m_scene.reset();    // Destroys scene, which then destroys objects/meshes/materials
    doneCurrent();
    qDebug() << "OpenGLView destroyed.";
}

void OpenGLView::initializeGL() {
    initializeOpenGLFunctions(); // Must be called once per context

    qDebug() << "OpenGL Version:" << (const char*)glGetString(GL_VERSION);
    qDebug() << "GLSL Version:" << (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION);
    qDebug() << "Vendor:" << (const char*)glGetString(GL_VENDOR);
    qDebug() << "Renderer:" << (const char*)glGetString(GL_RENDERER);

    // Global OpenGL settings
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE); // For anti-aliasing if supported by format
    glDepthFunc(GL_LESS);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // Dark teal background

    CHECK_GL_ERROR();

    // Initialize renderer
    m_renderer = std::make_unique<Renderer>();
    m_renderer->initialize();

    // Setup scene and objects
    m_scene = std::make_unique<Scene>();
    setupScene();

    // Setup input controller
    m_inputController = std::make_unique<InputController>(this);
    m_inputController->setCamera(m_scene->getCamera());

    // Connect input signals to input controller slots
    connect(this, &OpenGLView::mousePressed, m_inputController.get(), &InputController::handleMousePress);
    connect(this, &OpenGLView::mouseReleased, m_inputController.get(), &InputController::handleMouseRelease);
    connect(this, &OpenGLView::mouseMoved, m_inputController.get(), &InputController::handleMouseMove);
    connect(this, &OpenGLView::keyPressed, m_inputController.get(), &InputController::handleKeyPress);
    connect(this, &OpenGLView::keyReleased, m_inputController.get(), &InputController::handleKeyRelease);
    // Mouse wheel currently directly processed in onUpdate or could be connected to Camera
    // connect(this, &OpenGLView::wheelScrolled, m_inputController.get(), &InputController::handleMouseScroll);
}

void OpenGLView::resizeGL(int w, int h) {
    m_renderer->setViewport(0, 0, w, h);
    if (m_scene && m_scene->getCamera()) {
        m_scene->getCamera()->setAspectRatio(static_cast<float>(w) / static_cast<float>(h));
    }
    CHECK_GL_ERROR();
}

void OpenGLView::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    CHECK_GL_ERROR();

    if (m_renderer && m_scene) {
        m_renderer->render(m_scene.get());
    }
    CHECK_GL_ERROR();
}

void OpenGLView::mousePressEvent(QMouseEvent *event) {
    emit mousePressed(event);
    // Capture mouse for continuous movement
    if (event->button() == Qt::RightButton) {
        setCursor(Qt::BlankCursor); // Hide cursor
        grabMouse(); // Grab mouse events even when outside the widget
    }
}

void OpenGLView::mouseReleaseEvent(QMouseEvent *event) {
    emit mouseReleased(event);
    if (event->button() == Qt::RightButton) {
        releaseMouse(); // Release mouse grab
        setCursor(Qt::ArrowCursor); // Restore cursor
    }
}

void OpenGLView::mouseMoveEvent(QMouseEvent *event) {
    emit mouseMoved(event);
    if (m_inputController->m_rightMousePressed) { // Access private member for simplicity, or make a public getter
        // Recenter cursor to prevent it from going off-screen
        QPoint globalCenter = mapToGlobal(rect().center());
        QCursor::setPos(globalCenter);
        m_inputController->m_lastMousePos = rect().center(); // Update controller's last pos
    }
}

void OpenGLView::keyPressEvent(QKeyEvent *event) {
    emit keyPressed(event);
    // Do not call event->ignore() if we want parent widgets to also handle some events
    // For now, only OpenGLView handles keys related to 3D navigation
}

void OpenGLView::keyReleaseEvent(QKeyEvent *event) {
    emit keyReleased(event);
}

void OpenGLView::wheelEvent(QWheelEvent *event) {
    if (m_scene && m_scene->getCamera()) {
        m_scene->getCamera()->processMouseScroll(event->angleDelta().y() / 120.0f);
    }
}

void OpenGLView::onUpdate() {
    qint64 currentFrameTime = m_elapsedTimer.elapsed();
    m_deltaTime = (currentFrameTime - m_lastFrameTime) / 1000.0f; // Convert ms to seconds
    m_lastFrameTime = currentFrameTime;

    if (m_inputController) {
        m_inputController->update(m_deltaTime); // Process continuous input
    }
    // Update scene logic
    if (m_scene) {
        m_scene->update(m_deltaTime);
    }

    update(); // Request a repaint
}

void OpenGLView::setupScene() {
    // Generate meshes
    std::shared_ptr<Mesh> cubeMesh = AssetLoader::createCubeMesh();
    if (cubeMesh) cubeMesh->setupMesh(); else qDebug() << "Failed to create cube mesh.";

    std::shared_ptr<Mesh> sphereMesh = AssetLoader::createSphereMesh(40, 40);
    if (sphereMesh) sphereMesh->setupMesh(); else qDebug() << "Failed to create sphere mesh.";

    // Generate materials
    std::shared_ptr<Material> defaultMaterial = AssetLoader::createDefaultMaterial();
    std::shared_ptr<Material> redMaterial = AssetLoader::createRedMaterial();
    std::shared_ptr<Material> blueMaterial = AssetLoader::createBlueMaterial();

    // Create and add objects to the scene
    if (cubeMesh && defaultMaterial) {
        auto cube1 = std::make_unique<Object3D>("Cube1", cubeMesh, defaultMaterial);
        cube1->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
        cube1->setScale(glm::vec3(1.0f));
        m_scene->addObject(std::move(cube1));
    }

    if (sphereMesh && redMaterial) {
        auto sphere1 = std::make_unique<Object3D>("Sphere1", sphereMesh, redMaterial);
        sphere1->setPosition(glm::vec3(2.0f, 0.0f, 0.0f));
        sphere1->setScale(glm::vec3(0.8f));
        m_scene->addObject(std::move(sphere1));
    }

    if (cubeMesh && blueMaterial) {
        auto cube2 = std::make_unique<Object3D>("Cube2", cubeMesh, blueMaterial);
        cube2->setPosition(glm::vec3(-2.0f, 0.0f, 0.0f));
        cube2->setScale(glm::vec3(0.7f));
        cube2->setRotation(glm::vec3(0.0f, 1.0f, 0.0f), 45.0f);
        m_scene->addObject(std::move(cube2));
    }

    // You can add more objects, customize positions, rotations, scales
}

```

**30. `src/ui/MainWindow.h`**
```cpp
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QTabWidget> // Not strictly needed, but common for UI elements
#include <QDebug>

#include "OpenGLView.h"

// The main application window
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    OpenGLView* m_openGLView;
};

#endif // MAINWINDOW_H
```

**31. `src/ui/MainWindow.cpp`**
```cpp
#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Basic 3D Viewer");
    setMinimumSize(800, 600);

    // Central widget to hold the OpenGL view
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0); // Remove margins for the OpenGL view

    m_openGLView = new OpenGLView(centralWidget);
    mainLayout->addWidget(m_openGLView);

    setCentralWidget(centralWidget);

    qDebug() << "MainWindow created.";
}

MainWindow::~MainWindow() {
    qDebug() << "MainWindow destroyed.";
}
```

**32. `assets/textures/default_diffuse.png`**
(This is a 1x1 white pixel PNG. Create this file at `assets/textures/default_diffuse.png`)
```
(binary content for a 1x1 white PNG image)
```
To create this file, you can use any image editor to make a 1x1 white PNG and save it as `default_diffuse.png` in the `assets/textures/` directory relative to your `CMakeLists.txt`.

**Explanation and Usage:**

**To Compile and Run:**

1.  **Save all files** into the directory structure described in the `Detailed Technical Specifications` (under `8.1. Project Structure`).
    *   `basic_3d_viewer/`
        *   `CMakeLists.txt`
        *   `src/` (contains `main.cpp`, `app/`, `ui/`, `input/`, `scene/`, `assets/`, `graphics/`, `common/` folders)
        *   `shaders/` (contains `basic.vert`, `basic.frag`)
        *   `assets/textures/` (contains `default_diffuse.png`)
        *   `build/` (this will be created by CMake)

2.  **Ensure Dependencies are Met:**
    *   **CMake:** Install CMake (e.g., `brew install cmake` on macOS).
    *   **Qt 6:** Install Qt 6.x. The easiest way is via the official Qt Installer. Ensure Qt environment variables are set or CMake can find it.
    *   **GLM:** Install GLM (e.g., `brew install glm` on macOS) or place its header files in a location discoverable by your compiler/CMake. If CMake fails to find GLM, you might need to set `GLM_INCLUDE_DIR` manually in the CMake command.

3.  **Build Steps:**
    *   Open your terminal.
    *   Navigate to the `basic_3d_viewer` directory.
    *   Create a build directory: `mkdir build`
    *   Navigate into the build directory: `cd build`
    *   Run CMake to configure the project (replace `/path/to/Qt6.x.x/clang_64` with your actual Qt install path if CMake doesn't find it automatically):
        ```bash
        cmake .. -DCMAKE_PREFIX_PATH="/Users/your_user/Qt/6.6.1/macos"
        ```
        (Adjust the Qt version and path as per your installation. Homebrew Qt paths might be `/opt/homebrew/opt/qt@6/lib/cmake`)
    *   Compile the project: `cmake --build .`
    *   Run the application (from the build directory):
        ```bash
        ./Basic3DViewer.app/Contents/MacOS/Basic3DViewer
        ```
        Or, if built directly into the build folder:
        ```bash
        ./Basic3DViewer
        ```
        (The exact executable path depends on how CMake/Xcode generates the app bundle.)

**Interaction:**

*   **Camera Movement:** Use `W`, `A`, `S`, `D` for forward, left, backward, right movement. `Space` for up, `Ctrl` for down.
*   **Camera Look:** Hold **Right Mouse Button** and drag the mouse to look around. The cursor will disappear and reappear when the button is released.
*   **Zoom (FOV):** Use the **Mouse Scroll Wheel** to adjust the field of view.

This comprehensive implementation provides a functional macOS desktop application to display basic 3D objects as per the architecture document. It includes modern C++ practices, smart pointers, GLM for math, Qt for UI/windowing and OpenGL context management, and a modular structure.