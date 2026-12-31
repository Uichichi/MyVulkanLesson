#include "vkEngine/simple_rendersystem.hpp"
#include "vkEngine/device.hpp"
#include "vulkan/vulkan.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_Z_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <memory>
#include <vector>



namespace vkEG {
    struct SimplePushConstantData{
        glm::mat4 transform{1.f};
        //要求字节对齐
        alignas(16)
        glm::vec3 color;
    };
    SimpleRendersystem::SimpleRendersystem(Device& device,vk::RenderPass renderPass):device_(device) {
        createPipelineLayout();
        createPipeline(renderPass);
    }

    SimpleRendersystem::~SimpleRendersystem(){
        device_.device().destroyPipelineLayout(pipelineLayout_);
    }


    void SimpleRendersystem::createPipelineLayout(){
        vk::PushConstantRange pushConstantRange;
        pushConstantRange.setStageFlags(vk::ShaderStageFlagBits::eVertex | vk::ShaderStageFlagBits::eFragment)
                         .setOffset(0)
                         .setSize(sizeof(SimplePushConstantData));


        vk::PipelineLayoutCreateInfo pipelineLayoutInfo;
        pipelineLayoutInfo.setSetLayoutCount(0)
                          .setPSetLayouts(nullptr)
                          .setPushConstantRangeCount(1)
                          .setPPushConstantRanges(&pushConstantRange);
        pipelineLayout_ = device_.device().createPipelineLayout(pipelineLayoutInfo);
    };
    void SimpleRendersystem::createPipeline(vk::RenderPass renderPass){
        PipelineConfigInfo pipelineConfig{};
        Pipeline::defaultPipelineConfigInfo(pipelineConfig);
        pipelineConfig.renderPass = renderPass;
        pipelineConfig.pipelineLayout = pipelineLayout_;
        pipeline_ = std::make_unique<Pipeline>(device_,pipelineConfig,"simple_shader.vert.spv","simple_shader.frag.spv");
    };

    void SimpleRendersystem::renderObjects(vk::CommandBuffer commandBuffer,std::vector<Object>& objects,const Camera& camera){
        pipeline_->bind(commandBuffer);

        auto projectionView = camera.getProjection() * camera.getView();

        for (auto& obj: objects) {
            /*//绕y轴旋转
            obj.transform_.rotation.y = glm::mod(obj.transform_.rotation.y + 0.001f,glm::two_pi<float>());
            //绕x轴旋转
            obj.transform_.rotation.x = glm::mod(obj.transform_.rotation.x + 0.0005f,glm::two_pi<float>());
            */

            SimplePushConstantData push{};
            //颜色从深蓝到浅蓝
            push.color = obj.color_;
            //临时cpu处理旋转矩阵
            push.transform = projectionView * obj.transform_.mat4();
            //推送常量通常用于存储变换矩阵
            commandBuffer.pushConstants(pipelineLayout_,vk::ShaderStageFlagBits::eVertex|vk::ShaderStageFlagBits::eFragment,0,sizeof(SimplePushConstantData),&push);

            obj.model_->bind(commandBuffer);
            obj.model_->draw(commandBuffer);
        }
    };

}
