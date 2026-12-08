#include "BucketRenderer.h"

#include <utility>
#include <algorithm>
#include <thread>
#include <chrono>

#include "framebuffer/Framebuffer.h"

BucketRenderer::BucketRenderer(
    Framebuffer& frame_buffer, 
    int bucket_size,
    std::function<Color(int, int)> render_function
): 
    framebuffer_(frame_buffer),
    renderFunction_(std::move(render_function))
{
    updateBucketRenderer(bucket_size);
}


void BucketRenderer::updateBucketRenderer(int bucket_size)
{
    bucketSize_ = bucket_size;
    int width = framebuffer_.getWidth();
    int height = framebuffer_.getHeight();

    bucketsPerRow_ = (width + (bucketSize_ - 1)) / bucketSize_;
    
    int _buckets_per_column = (height + (bucketSize_ - 1)) / bucketSize_; 
    totalNumberOfBuckets_ = bucketsPerRow_ * _buckets_per_column;
}


int BucketRenderer::getBucketCount() const
{
    return totalNumberOfBuckets_;
}


void BucketRenderer::renderBucket(int bucket_index)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    int column_index = bucket_index % bucketsPerRow_;
    int row_index = bucket_index / bucketsPerRow_;

    // pixel coordinates:
    int pixel_start_x = column_index * bucketSize_;
    int pixel_end_x = std::min(framebuffer_.getWidth(), pixel_start_x + bucketSize_);
    
    int pixel_start_y = row_index * bucketSize_;
    int pixel_end_y = std::min(framebuffer_.getHeight(), pixel_start_y + bucketSize_);

    for (int y = pixel_start_y; y < pixel_end_y; y++)
    {
        for (int x = pixel_start_x; x < pixel_end_x; x++)
        {
            framebuffer_.setPixel(x, y, renderFunction_(x,y));
        }
    }
}