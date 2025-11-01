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