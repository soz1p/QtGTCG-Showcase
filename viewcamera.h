#pragma once
#include <QMatrix4x4>
#include <QVector3D>
class ViewCamera {
  public:
    enum class View { TOP, FRONT, SIDE, PERSPECTIVE };
    void setView(View v) {
        _view = v;
        reset();
    }
    View view() const { return _view; }
    void fit(QVector3D center, float radius) {
        _target = center;
        _radius = qMax(radius, .01f);
    }
    void reset() {
        _zoom = 1;
        _yaw = -35;
        _pitch = 25;
    }
    void zoom(float steps);
    void orbit(float dx, float dy);
    float zoomFactor() const { return _zoom; }
    QVector3D eye() const;
    QMatrix4x4 viewMatrix() const;
    QMatrix4x4 projection(int width, int height) const;

  private:
    View _view = View::PERSPECTIVE;
    QVector3D _target;
    float _radius = 3, _zoom = 1, _yaw = -35, _pitch = 25;
};
