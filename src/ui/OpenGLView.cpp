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