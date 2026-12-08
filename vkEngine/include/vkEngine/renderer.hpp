#pragma once

#include <cassert>
#include <vector>
#include "memory"

#include "vkEngine/device.hpp"
#include "vkEngine/swapchain.hpp"
#include "vkEngine/window.hpp"



namespace vkEG {
    class Renderer{
        public:
            Renderer(Window& appWindow,Device& appDevice);
            ~Renderer();
            //删除拷贝构造和移动构造
            Renderer(const Renderer&) = delete;
            Renderer& operator=(const Renderer&) = delete;

            vk::RenderPass getSwapchainRenderPass() const {return swapchain_->getRenderPass();}
            float getAspectRatio() const {return swapchain_->extentAspectRatio();}
            bool isFrameInProgress() const{return isFrameStarted_;};
            vk::CommandBuffer getCurrentCommandBuffer() const {
                assert(isFrameStarted_ && "Cannot get command buffer when frame is not in progress");
                return commandBuffers_[currentFrameIndex_];
            }

            vk::CommandBuffer beginFrame();
            void endFrame();
            void beginSwapchainRenderPass(vk::CommandBuffer commandBuffer);
            void endSwapchainRenderPass(vk::CommandBuffer commandBuffer);

            int getFrameIndex() const{
                assert(isFrameStarted_ && "Cannot get frame index when frame is not in progress");
                return currentFrameIndex_;
            }

        private:
            void createCommandBuffers();
            void freeCommandBuffers();
            void recreateSwapchain();

            Window& window_;
            Device& device_;
            std::unique_ptr<Swapchain> swapchain_;
            std::vector<vk::CommandBuffer> commandBuffers_;

            uint32_t currentImageIndex_;
            int currentFrameIndex_{0};
            bool isFrameStarted_{false};
    };

}
