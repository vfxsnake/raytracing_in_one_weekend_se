#pragma once

#include "math/Vec3.h"
#include "framebuffer/Color.h"
#include "Ray.h"

inline Color trace(const Ray& ray)
{
    Vec3 normalized_direction = Vec3::unitVector(ray.direction);

    // color gradient pattern
    // mapping the y gradient to a blend factor 
    double blend_factor = (normalized_direction.y + 1) * 0.5;
    
    Color _white(1.0);
    Color _light_blue = {0.5, 0.7, 1.0};

    return (_white * (1 - blend_factor)) + (_light_blue * blend_factor);
}