#include "linesegment3D.h"
void LineSegment3D::init() {
    clear();
    append(_p0.position(), _color, _normalP0);
    append(_p1.position(), _color, _normalP1);
    _indices = {0, 1};
}
