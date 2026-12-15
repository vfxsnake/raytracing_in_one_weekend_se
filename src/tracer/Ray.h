#pragma once

#include "math/Vec3.h"

struct Ray
{
    Point3 origin = {0.0, 0.0, 0.0};
    Vec3 direction = {0.0, 0.0, 0.0};

    Point3 positionAt(double direction_factor) const
    {
        return origin + (direction * direction_factor);
    }
};
