#pragma once

#include <thread>
#include <atomic>
#include <vector>

// forward declarations
class BucketRenderer;

class BucketScheduler
{
public:
    explicit BucketScheduler(BucketRenderer& bucket_renderer);

    void startRenderBuckets();

    void stopRenderBuckets();

private:
    void initializeScheduler();

    void executeRender(std::stop_token stop_token);

    BucketRenderer& bucketRenderer_;
    std::atomic<int> nextAvailableBucketIndex_ = 0;
    int totalNumberOfBuckets_ = 0;

    // workers needs to be created last so the destructor destroys it first.
    std::vector<std::jthread> workers_;
};