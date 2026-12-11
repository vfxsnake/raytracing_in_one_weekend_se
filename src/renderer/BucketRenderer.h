#pragma once

#include <functional>

#include "framebuffer/Color.h"

// forward declarations
class Framebuffer;

class BucketRenderer
{
public:
    BucketRenderer(
        Framebuffer& frame_buffer, 
        int bucket_size,
        std::function<RGBA_8(int, int)> render_function
    );

    int getBucketCount() const;
    void updateBucketRenderer(int bucket_size);
    void renderBucket(int bucket_index);

private:

    Framebuffer& framebuffer_;
    int bucketSize_ = 0;
    int bucketsPerRow_ = 0;
    int totalNumberOfBuckets_ = 0;
    std::function<RGBA_8(int, int)> renderFunction_;
};