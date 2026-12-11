#pragma once

#include <cstdint>

#include "math/Vec3.h"

using Color = Vec3;

struct RGBA_8
{
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;
    uint8_t a = 0;

    static RGBA_8 fromColor(const Color& color)
    {
        return {
            static_cast<uint8_t>(color.x * 255.999),
            static_cast<uint8_t>(color.y * 255.999),
            static_cast<uint8_t>(color.z * 255.999),
            255
        };
    }
};

static_assert(sizeof(RGBA_8) == 4, "RGBA_8 must be tightly packed RGBA for GPU upload" );
