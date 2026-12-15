#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <cstdint>
#include <memory>

#include "framebuffer/Framebuffer.h"
#include "framebuffer/Color.h"
#include "ui/RenderView.h"
#include "ui/ControlPanel.h"
#include "settings/Settings.h"
#include "renderer/BucketRenderer.h"
#include "scene/camera/Camera.h"
#include "scheduler/BucketScheduler.h"


// forward declarations
class VulkanContext;
class SwapChain;
class DisplayPipeline;
class ImGuiLayer;

class Application
{
public:
    Application();
    ~Application();

    void run();
    
private:
    void initWindow();
    void mainLoop();

    void initVulkan();

    RGBA_8 rayTrace(int x, int y) const;

    static constexpr uint32_t WINDOW_WIDTH = 1600;
    static constexpr uint32_t WINDOW_HEIGHT = 900;

    ViewSettings viewSettings_;
    RenderSettings renderSettings_;

    GLFWwindow* window_ = nullptr;

    Camera camera_;
    Framebuffer framebuffer_;
    BucketRenderer bucketRenderer_;
    BucketScheduler bucketScheduler_;
    RenderView renderView_;
    ControlPanel controlPanel_;



    // vulkan unique pointer objects
    std::unique_ptr<VulkanContext> context_;
    std::unique_ptr<SwapChain> swapChain_;
    std::unique_ptr<ImGuiLayer> imguiLayer_;
    std::unique_ptr<DisplayPipeline> displayPipeline_;
};