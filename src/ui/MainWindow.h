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