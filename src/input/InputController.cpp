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