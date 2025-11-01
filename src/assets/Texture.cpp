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