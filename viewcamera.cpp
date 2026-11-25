#include "viewcamera.h"
#include <algorithm>
#include <cmath>
void ViewCamera::zoom(float steps) {
    if (!std::isfinite(steps))
        return;
    _zoom = std::clamp(_zoom * std::exp(-std::clamp(steps, -100.f, 100.f) * .12f), .2f, 20.f);
}
void ViewCamera::orbit(float dx, float dy) {
    if (_view != View::PERSPECTIVE || !std::isfinite(dx) || !std::isfinite(dy))
        return;
    _yaw = std::remainder(_yaw - dx * .3f, 360.f);
    _pitch = std::clamp(_pitch + dy * .3f, -89.f, 89.f);
}
QVector3D ViewCamera::eye() const {
    float distance = _radius * 3 * (_view == View::PERSPECTIVE ? _zoom : 1.f);
    switch (_view) {
    case View::TOP:
        return _target + QVector3D(0, distance, 0);
    case View::FRONT:
        return _target + QVector3D(0, 0, distance);
    case View::SIDE:
        return _target + QVector3D(distance, 0, 0);
    case View::PERSPECTIVE:
        break;
    }
    constexpr float radians = .017453292519943295f;
    float yaw = _yaw * radians, pitch = _pitch * radians;
    return _target + QVector3D(std::sin(yaw) * std::cos(pitch), std::sin(pitch),
                               std::cos(yaw) * std::cos(pitch)) *
                         distance;
}
QMatrix4x4 ViewCamera::viewMatrix() const {
    QMatrix4x4 m;
    m.lookAt(eye(), _target, _view == View::TOP ? QVector3D(0, 0, -1) : QVector3D(0, 1, 0));
    return m;
}
QMatrix4x4 ViewCamera::projection(int width, int height) const {
    QMatrix4x4 m;
    float aspect = float(std::max(width, 1)) / float(std::max(height, 1));
    float farPlane = std::max(1000.f, _radius * 1000);
    if (_view == View::PERSPECTIVE)
        m.perspective(45, aspect, .01f, farPlane);
    else {
        float h = _radius * 1.2f * _zoom;
        m.ortho(-h * aspect, h * aspect, -h, h, .01f, farPlane);
    }
    return m;
}
