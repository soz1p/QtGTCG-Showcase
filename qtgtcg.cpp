#include "qtgtcg.h"
#include "meshglwidget3D.h"
#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QStatusBar>
#include <QVBoxLayout>
QtGTCG::QtGTCG(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("QtGTCG | OpenGL Multiview Geometry");
    resize(1120, 850);
    auto *central = new QWidget(this);
    setCentralWidget(central);
    auto *grid = new QGridLayout(central);
    grid->setSpacing(8);
    auto scene = std::make_shared<Mesh3D>();
    scene->runTest();
    const QString names[4] = {"TOP  |  XZ", "FRONT  |  XY", "SIDE  |  ZY", "PERSPECTIVE  |  ORBIT"};
    const MeshGLWidget3D::CameraView views[4] = {
        MeshGLWidget3D::CameraView::TOP, MeshGLWidget3D::CameraView::FRONT,
        MeshGLWidget3D::CameraView::SIDE, MeshGLWidget3D::CameraView::PERSPECTIVE};
    for (int i = 0; i < 4; ++i) {
        auto *frame = new QFrame(central);
        auto *column = new QVBoxLayout(frame);
        column->setContentsMargins(1, 1, 1, 1);
        auto *label = new QLabel(names[i], frame);
        label->setStyleSheet("background:#192738;color:#e7eff9;padding:8px;font-weight:bold;");
        auto *viewport = new MeshGLWidget3D(scene, views[i], frame);
        viewport->setObjectName("viewport" + QString::number(i));
        connect(viewport, &MeshGLWidget3D::renderingFailed, this,
                [this](const QString &e) { statusBar()->showMessage(e); });
        column->addWidget(label);
        column->addWidget(viewport, 1);
        grid->addWidget(frame, i / 2, i % 2);
    }
    for (int i = 0; i < 2; ++i) {
        grid->setRowStretch(i, 1);
        grid->setColumnStretch(i, 1);
    }
    statusBar()->showMessage(
        "Wheel: zoom each view   |   Left-drag: perspective orbit   |   R: reset focused view");
}
