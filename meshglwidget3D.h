#pragma once
#include "mesh3D.h"
#include "renderbatch.h"
#include "viewcamera.h"
#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWidget>
#include <QPoint>
#include <memory>
class MeshGLWidget3D : public QOpenGLWidget, protected QOpenGLFunctions {
    Q_OBJECT
  public:
    using CameraView = ViewCamera::View;
    MeshGLWidget3D(std::shared_ptr<const Mesh3D> scene, CameraView view, QWidget *parent = nullptr);
    ~MeshGLWidget3D() override;
    void setCameraView(CameraView view);
    bool rendererReady() const { return _ready; }
    QString rendererError() const { return _error; }
    int drawCount() const { return static_cast<int>(_commands.size()); }
    void resetCamera();
  signals:
    void renderingFailed(const QString &message);

  protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

  private:
    using DrawCommand = RenderCommand;
    void cleanupGL();
    void fail(const QString &message);
    bool initBuffers();
    std::shared_ptr<const Mesh3D> _scene;
    ViewCamera _camera;
    QPoint _lastMousePos;
    std::unique_ptr<QOpenGLShaderProgram> _program;
    QOpenGLVertexArrayObject _vao;
    QOpenGLBuffer _vbo{QOpenGLBuffer::VertexBuffer}, _ebo{QOpenGLBuffer::IndexBuffer};
    std::vector<DrawCommand> _commands;
    bool _ready = false;
    QString _error;
};
