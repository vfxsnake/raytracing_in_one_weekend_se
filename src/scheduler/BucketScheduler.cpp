#include "BucketScheduler.h"

#include <algorithm>

#include "renderer/BucketRenderer.h"

BucketScheduler::BucketScheduler(BucketRenderer& bucket_renderer):
    bucketRenderer_(bucket_renderer)
{
}


void BucketScheduler::initializeScheduler()
{
    totalNumberOfBuckets_ = bucketRenderer_.getBucketCount();
    nextAvailableBucketIndex_.store(0);
}


void BucketScheduler::startRenderBuckets()
{
    initializeScheduler();

    int workers_count = std::max(
        1,
        static_cast<int>(std::thread::hardware_concurrency()) - 2
    );

    workers_.reserve(workers_count);

    for (int i = 0; i < workers_count; i++)
    {
        workers_.emplace_back(
            [this](std::stop_token stop_token)  // lambda function
            {
                executeRender(stop_token);
            }
        );
    }

}


void BucketScheduler::executeRender(std::stop_token stop_token)
{
    while (!stop_token.stop_requested())
    {
        int current_bucket_index = nextAvailableBucketIndex_.fetch_add(1);
        if (current_bucket_index >= totalNumberOfBuckets_)
        {
            return;
        }
        bucketRenderer_.renderBucket(current_bucket_index);
    }

}


void BucketScheduler::stopRenderBuckets()
{
    for (auto& worker : workers_)
    {
        worker.request_stop();
    }

    workers_.clear(); // because we are using jthread (join thread) the joining happens at destruction time.
                      // it does not required an explicit .join() call, as it will happen automatically.
}