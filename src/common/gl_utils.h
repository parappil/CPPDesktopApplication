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