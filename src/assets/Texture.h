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