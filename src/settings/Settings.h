#pragma once

#include <cstdint>

struct ViewSettings
{
    float zoom = 1.0f;
    float zoomRatio = 1.25f;
    float zoomMinValue = 0.05f;
};


struct RenderSettings
{
    uint32_t width = 800;
    uint32_t height = 600;

    int bucket_size = 16;

    static constexpr uint32_t MIN_WIDTH = 16;
    static constexpr uint32_t MAX_WIDTH = 1920;
    
    static constexpr uint32_t MIN_HEIGHT = 16;
    static constexpr uint32_t MAX_HEIGHT = 1080;
};
