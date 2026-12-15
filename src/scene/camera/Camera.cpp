#include "Camera.h"

Camera::Camera(double width, double height)
{
    double _focal_length = 1.0;  // constant focal length
    double _viewport_height = 2;  // conventional viewport height
    double _viewport_width = _viewport_height * (width / height); // conventional viewport width

    Vec3 viewport_u = {_viewport_width, 0.0, 0.0};
    Vec3 viewport_v = {0.0, -_viewport_height, 0.0};
    
    deltaU_ = viewport_u / width;
    deltaV_ = viewport_v / height;

    Point3 viewport_top_left = center_ - 
                               Vec3(0.0, 0.0, _focal_length) - 
                               (viewport_u + viewport_v) * 0.5;
    
    topLeftCellCenter_ = viewport_top_left + (deltaU_ + deltaV_) * 0.5;
}


Ray Camera::emitRay(double x, double y) const
{
    Point3 cell_center = topLeftCellCenter_ + deltaU_ * x + deltaV_ * y;
    Vec3 direction = cell_center - center_;
    return {
        .origin = center_,
        .direction = direction
    };
}
