#pragma once

#include "math/Vec3.h"
#include "tracer/Ray.h"

class Camera
{
    
public:
    Camera(double width, double height);
    Ray emitRay(double x, double y) const;

private:
    Point3 center_ = {0.0, 0.0, 0.0};
    Point3 topLeftCellCenter_ = {0.0, 0.0, 0.0};
    Vec3 deltaU_ = {0.0, 0.0, 0.0};
    Vec3 deltaV_ = {0.0, 0.0 ,0.0};
};
