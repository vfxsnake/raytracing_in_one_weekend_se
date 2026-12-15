#include "Application.h"

#include <stdexcept>

#include <core/VulkanContext.h>
#include <core/SwapChain.h>

#include <imgui.h>

#include "ui/ImGuiLayer.h"
#include "display/DisplayPipeline.h"
#include "tracer/Ray.h"
#include "tracer/Trace.h"

Application::Application() :
    camera_(
        static_cast<double>(renderSettings_.width),
        static_cast<double>(renderSettings_.height)
    ),
    framebuffer_(renderSettings_.width, renderSettings_.height),
    bucketRenderer_(
        framebuffer_, 
        renderSettings_.bucketSize, 
        [this](int x, int y)  // lambda function for calling the pattern function.
        {
            return rayTrace(x,y);
        }
    ),
    bucketScheduler_(bucketRenderer_),
    renderView_(viewSettings_),
    controlPanel_(renderSettings_, viewSettings_)
{
    initWindow();
    initVulkan();
}


Application::~Application()
{
    bucketScheduler_.stopRenderBuckets();
    context_->getLogicalDevice().waitIdle();
    displayPipeline_.reset();
    imguiLayer_.reset();
    swapChain_.reset();
    context_.reset();
    glfwDestroyWindow(window_);
    glfwTerminate();
}


void Application::run()
{
    bucketScheduler_.startRenderBuckets();
    mainLoop();
}


void Application::initWindow()
{
    if (!glfwInit())
    {
        throw std::runtime_error("Unable to initialize GlFW");
    }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE); // the size is going to be constant for now.

    window_ = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Ray Tracing in One Weekend SE", nullptr, nullptr);
    if (!window_)
    {
        throw std::runtime_error("unable to create GLFW window");
    }
}


void Application::initVulkan()
{
    context_ = std::make_unique<VulkanContext>(window_);
    swapChain_ = std::make_unique<SwapChain>(*context_, window_);
    imguiLayer_ = std::make_unique<ImGuiLayer>(window_, *context_, *swapChain_);
    displayPipeline_ = std::make_unique<DisplayPipeline>(
        *context_, 
        *swapChain_,
        *imguiLayer_,
        renderSettings_.width,
        renderSettings_.height
    );
}


void Application::mainLoop()
{
    while (!glfwWindowShouldClose(window_))
    {   
        if(
            framebuffer_.getWidth() != static_cast<int>(renderSettings_.width) ||
            framebuffer_.getHeight() != static_cast<int>(renderSettings_.height)
        )
        {
            bucketScheduler_.stopRenderBuckets();
            camera_ = Camera(renderSettings_.width, renderSettings_.height);
            framebuffer_ = Framebuffer(
                static_cast<int>(renderSettings_.width),
                static_cast<int>(renderSettings_.height)
            );
            bucketRenderer_.updateBucketRenderer(renderSettings_.bucketSize);
            bucketScheduler_.startRenderBuckets();
            displayPipeline_->resize(renderSettings_.width, renderSettings_.height);
        }

        glfwPollEvents();
        imguiLayer_->beginFrame();
        
        // stoping rendering by escape key
        if (ImGui::IsKeyPressed(ImGuiKey_Escape, false))
        {
            bucketScheduler_.stopRenderBuckets();
        }
        
        // restarting the render with ctrl + enter keys
        if (ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_Enter))
        {
            bucketScheduler_.stopRenderBuckets();
            RGBA_8 clear_color{0, 0, 0, 0};
            framebuffer_.clear(clear_color);
            bucketScheduler_.startRenderBuckets();
        }


         // converting the display pipeline texture into imTextureID for ImGui
        // the static cast unwraps the vk::DescriptorSet into VkDescriptorSet (raw c handle)
        VkDescriptorSet descriptor_set = static_cast<VkDescriptorSet>(displayPipeline_->getImGuiDescriptorSet());
        ImTextureID texture_id = reinterpret_cast<ImTextureID>(descriptor_set);
        ImVec2 image_size = ImVec2(
            static_cast<float>(framebuffer_.getWidth()), 
            static_cast<float>(framebuffer_.getHeight())
        );
        
        // Render view class calls goes here
        renderView_.draw(image_size, texture_id);
        controlPanel_.draw();
        // temporary call for demo window, this will be discared later
        // ImGui::ShowDemoWindow();

        displayPipeline_->drawFrame(framebuffer_);
    }
}


RGBA_8 Application::rayTrace(int x, int y) const
{
    Ray ray = camera_.emitRay(
        static_cast<double>(x), 
        static_cast<double>(y)
    );

    Color gradient = trace(ray);
    
    return RGBA_8::fromColor(gradient);
}
