#include "meshglwidget3D.h"
#include <QDebug>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QOpenGLContext>
#include <QWheelEvent>
#include <algorithm>
#include <cmath>
#include <limits>
MeshGLWidget3D::MeshGLWidget3D(std::shared_ptr<const Mesh3D> scene, CameraView view,
                               QWidget *parent)
    : QOpenGLWidget(parent), _scene(std::move(scene)) {
    setMinimumSize(120, 120);
    setFocusPolicy(Qt::StrongFocus);
    _camera.setView(view);
    auto bounds = _scene->bounds();
    _camera.fit(bounds.first, bounds.second);
}
MeshGLWidget3D::~MeshGLWidget3D() {
    if (context())
        disconnect(context(), nullptr, this, nullptr);
    cleanupGL();
}
void MeshGLWidget3D::setCameraView(CameraView view) {
    _camera.setView(view);
    update();
}
void MeshGLWidget3D::resetCamera() {
    _camera.reset();
    update();
}
void MeshGLWidget3D::fail(const QString &message) {
    _ready = false;
    _error = message;
    qWarning().noquote() << message;
    emit renderingFailed(message);
}
void MeshGLWidget3D::initializeGL() {
    _error.clear();
    _ready = false;
    initializeOpenGLFunctions();
    connect(context(), &QOpenGLContext::aboutToBeDestroyed, this, &MeshGLWidget3D::cleanupGL,
            Qt::DirectConnection);
    glClearColor(.96f, .97f, .99f, 1);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    _program = std::make_unique<QOpenGLShaderProgram>();
    if (!_program->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/mesh3D.vs") ||
        !_program->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/mesh3D.fs") ||
        !_program->link()) {
        fail("Shader initialization failed: " + _program->log());
        return;
    }
    if (!_vao.create() || !_vbo.create() || !_ebo.create()) {
        fail("OpenGL buffer allocation failed");
        return;
    }
    _vao.bind();
    if (!initBuffers()) {
        _vao.release();
        return;
    }
    if (!_program->bind()) {
        fail("Cannot bind shader program");
        _vao.release();
        return;
    }
    _vbo.bind();
    _ebo.bind();
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, VertexStride * sizeof(float), nullptr);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, VertexStride * sizeof(float),
                          reinterpret_cast<void *>(3 * sizeof(float)));
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, VertexStride * sizeof(float),
                          reinterpret_cast<void *>(7 * sizeof(float)));
    for (unsigned i = 0; i < 3; ++i)
        glEnableVertexAttribArray(i);
    _vao.release();
    _program->release();
    _vbo.release();
    // The element-buffer binding belongs to its VAO; do not clear it while bound.
    _ready = true;
}
bool MeshGLWidget3D::initBuffers() {
    RenderBatch batch;
    try {
        batch = RenderBatch::build(*_scene);
    } catch (const std::exception &e) {
        fail(QString::fromUtf8(e.what()));
        return false;
    }
    auto &vertices = batch.vertices;
    auto &indices = batch.indices;
    _commands = std::move(batch.commands);
    if (vertices.size() > size_t(std::numeric_limits<int>::max()) / sizeof(float) ||
        indices.size() > size_t(std::numeric_limits<int>::max()) / sizeof(unsigned)) {
        fail("Scene exceeds QOpenGLBuffer size limits");
        return false;
    }
    _vbo.bind();
    _vbo.allocate(vertices.data(), int(vertices.size() * sizeof(float)));
    _ebo.bind();
    _ebo.allocate(indices.data(), int(indices.size() * sizeof(unsigned)));
    return true;
}
void MeshGLWidget3D::resizeGL(int, int) { /* paintGL uses the current logical aspect ratio. */
}
void MeshGLWidget3D::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (!_ready)
        return;
    _vao.bind();
    _program->bind();
    QMatrix4x4 model, view = _camera.viewMatrix();
    _program->setUniformValue("model", model);
    _program->setUniformValue("view", view);
    _program->setUniformValue("projection", _camera.projection(width(), height()));
    _program->setUniformValue("lightPos", QVector3D(8, 10, 8));
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    GLfloat pointRange[2] = {1, 1};
    glGetFloatv(GL_ALIASED_POINT_SIZE_RANGE, pointRange);
    glPointSize(std::clamp(8.f, pointRange[0], pointRange[1]));
    glLineWidth(1);
    auto draw = [&](const DrawCommand &c) {
        _program->setUniformValue("unlit", c.type != GL_TRIANGLES);
        glDrawElements(c.type, GLsizei(c.count), GL_UNSIGNED_INT,
                       reinterpret_cast<const void *>(size_t(c.first) * sizeof(unsigned)));
    };
    std::vector<const DrawCommand *> transparent;
    for (const auto &c : _commands) {
        if (c.transparent)
            transparent.push_back(&c);
        else
            draw(c);
    }
    // Triangle-centroid sorting is per view, not general order-independent transparency.
    std::stable_sort(transparent.begin(), transparent.end(), [&](const auto *a, const auto *b) {
        return view.map(a->center).z() < view.map(b->center).z();
    });
    glEnable(GL_BLEND);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (const auto *c : transparent)
        draw(*c);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    _vao.release();
    _program->release();
}
void MeshGLWidget3D::cleanupGL() {
    if (!context())
        return;
    makeCurrent();
    _vao.destroy();
    _vbo.destroy();
    _ebo.destroy();
    _program.reset();
    _ready = false;
    doneCurrent();
}
void MeshGLWidget3D::wheelEvent(QWheelEvent *event) {
    _camera.zoom(float(event->angleDelta().y()) / 120);
    update();
    event->accept();
}
void MeshGLWidget3D::mousePressEvent(QMouseEvent *event) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    _lastMousePos = event->position().toPoint();
#else
    _lastMousePos = event->pos();
#endif
    setFocus();
    event->accept();
}
void MeshGLWidget3D::mouseMoveEvent(QMouseEvent *event) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QPoint position = event->position().toPoint();
#else
    QPoint position = event->pos();
#endif
    if (event->buttons() & Qt::LeftButton) {
        QPoint delta = position - _lastMousePos;
        _camera.orbit(float(delta.x()), float(delta.y()));
        update();
    }
    _lastMousePos = position;
    event->accept();
}
void MeshGLWidget3D::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_R) {
        resetCamera();
        event->accept();
    } else
        QOpenGLWidget::keyPressEvent(event);
}
