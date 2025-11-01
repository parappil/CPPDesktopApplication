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