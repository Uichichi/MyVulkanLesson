#include "vkEngine/pipeline.hpp"
#include "vkEngine/device.hpp"
#include "vulkan/vulkan.hpp"

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>

#include "vkEngine/model.hpp"
namespace vkEG{
    Pipeline::Pipeline(Device &device,const PipelineConfigInfo& configInfo,const std::string& vertFilepath,const std::string& fragFilepath)
    : device_{device}{
        createGraphicsPipeline(configInfo,vertFilepath,fragFilepath);
    };
    Pipeline::~Pipeline(){
        device_.device().destroyShaderModule(vertShaderModule_);
        device_.device().destroyShaderModule(fragShaderModule_);
        device_.device().destroyPipeline(graphicsPipeline_);
    };
    std::vector<char> Pipeline::readFile(const std::string& filepath){
        std::ifstream file{filepath,std::ios::ate|std::ios::binary};

        if(!file.is_open()){
            std::cout<<"open file failed"<<filepath<<std::endl;
        }
        size_t fileSize =  static_cast<size_t>(file.tellg());
        std::vector<char> buffer(fileSize);

        file.seekg(0);
        file.read(buffer.data(), fileSize);

        file.close();
        return buffer;
    };
    // 加载着色器，结合顶点布局和各阶段配置创建图形管线。
    void Pipeline::createGraphicsPipeline(const PipelineConfigInfo& configInfo,const std::string& vertFilepath,const std::string& fragFilepath){
        auto vertCode = readFile(vertFilepath);
        auto fragCode = readFile(fragFilepath);

        createShaderModle(vertCode, vertShaderModule_);
        createShaderModle(fragCode, fragShaderModule_);

        if (configInfo.renderPass == nullptr || configInfo.pipelineLayout == nullptr) {
            return;
        }

        vk::PipelineShaderStageCreateInfo shaderStages[] = {
            vk::PipelineShaderStageCreateInfo{}
                .setStage(vk::ShaderStageFlagBits::eVertex)
                .setModule(vertShaderModule_)
                .setPName("main"),
            vk::PipelineShaderStageCreateInfo{}
                .setStage(vk::ShaderStageFlagBits::eFragment)
                .setModule(fragShaderModule_)
                .setPName("main")
        };
        auto bindingDescriputions = Model::Vertex::getBindingDescriputions();
        auto attributeDescriputions = Model::Vertex::getAttributeDescriputions();
        vk::PipelineVertexInputStateCreateInfo vertexInputInfo{};
        vertexInputInfo.setVertexBindingDescriptionCount(static_cast<uint32_t>(bindingDescriputions.size()))
                       .setPVertexBindingDescriptions(bindingDescriputions.data())
                       .setVertexAttributeDescriptionCount(static_cast<uint32_t>(attributeDescriputions.size()))
                       .setPVertexAttributeDescriptions(attributeDescriputions.data());

        /*vk::PipelineViewportStateCreateInfo viewportInfo;
        viewportInfo.setViewportCount(1)                               
                    .setPViewports(nullptr)
                    .setScissorCount(1)
                    .setPScissors(nullptr);*/


        vk::GraphicsPipelineCreateInfo pipelineInfo{};
        pipelineInfo.setStageCount(2)
                    .setPStages(shaderStages)
                    .setPVertexInputState(&vertexInputInfo)
                    .setPInputAssemblyState(&configInfo.inputAssemblyInfo)
                    .setPViewportState(&configInfo.viewportInfo)
                    .setPRasterizationState(&configInfo.rasterizationInfo)
                    .setPMultisampleState(&configInfo.multisampleInfo)
                    .setPColorBlendState(&configInfo.colorBlendInfo)
                    .setPDepthStencilState(&configInfo.depthStencilInfo)
                    .setLayout(configInfo.pipelineLayout)
                    .setRenderPass(configInfo.renderPass)
                    .setSubpass(configInfo.subpass)
                    .setBasePipelineHandle(nullptr)
                    .setBasePipelineIndex(-1)
                    .setPDynamicState(&configInfo.dynamicStateInfo);

        auto result = device_.device().createGraphicsPipeline(nullptr, pipelineInfo);
        graphicsPipeline_ = result.value;
    };
    void Pipeline::createShaderModle(const std::vector<char>& code,vk::ShaderModule& shaderModule){
        vk::ShaderModuleCreateInfo createInfo;
        createInfo.setCodeSize(code.size())
                  .setPCode(reinterpret_cast<const uint32_t*>(code.data()));
        shaderModule = device_.device().createShaderModule(createInfo);
    };
    // 设置三角形绘制、光栅化、深度测试等默认状态，并启用动态视口和裁剪。
    void Pipeline::defaultPipelineConfigInfo(PipelineConfigInfo& configInfo){
            
            configInfo.inputAssemblyInfo.setTopology(vk::PrimitiveTopology::eTriangleList)
                                        .setPrimitiveRestartEnable(vk::False);
            
            configInfo.viewportInfo.setViewportCount(1)
                                   .setPViewports(nullptr)
                                   .setScissorCount(1)
                                   .setPScissors(nullptr);

            configInfo.rasterizationInfo.setDepthClampEnable(vk::False)
                                        .setRasterizerDiscardEnable(vk::False)
                                        .setPolygonMode(vk::PolygonMode::eFill)
                                        .setLineWidth(1.0f)
                                        //丢弃模式
                                        .setCullMode(vk::CullModeFlagBits::eNone)
                                        .setFrontFace(vk::FrontFace::eClockwise)
                                        .setDepthBiasEnable(vk::False)
                                        //深度值暂时禁用
                                        .setDepthBiasClamp(0.0f)
                                        .setDepthBiasConstantFactor(0.0f)
                                        .setDepthBiasSlopeFactor(0.0f);
            
            configInfo.multisampleInfo.setSampleShadingEnable(vk::False)
                                      .setRasterizationSamples(vk::SampleCountFlagBits::e1)
                                      .setMinSampleShading(1.0f)
                                      .setPSampleMask(nullptr)
                                      .setAlphaToCoverageEnable(vk::False)
                                      .setAlphaToOneEnable(vk::False);

            configInfo.colorBlendAttachment.setColorWriteMask(vk::ColorComponentFlagBits::eR |
                                                                vk::ColorComponentFlagBits::eG |
                                                                vk::ColorComponentFlagBits::eB |
                                                                vk::ColorComponentFlagBits::eA)
                                           .setBlendEnable(vk::False)
                                           .setSrcColorBlendFactor(vk::BlendFactor::eOne)
                                           .setDstColorBlendFactor(vk::BlendFactor::eZero)
                                           .setColorBlendOp(vk::BlendOp::eAdd)
                                           .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
                                           .setDstAlphaBlendFactor(vk::BlendFactor::eZero)
                                           .setAlphaBlendOp(vk::BlendOp::eAdd);

            configInfo.colorBlendInfo.setLogicOpEnable(vk::False)
                                     .setLogicOp(vk::LogicOp::eCopy)
                                     .setAttachmentCount(1)
                                     .setPAttachments(&configInfo.colorBlendAttachment)
                                     .setBlendConstants({0.0f, 0.0f, 0.0f, 0.0f});

            configInfo.depthStencilInfo.setDepthTestEnable(vk::True)
                                       .setDepthWriteEnable(vk::True)
                                       .setDepthCompareOp(vk::CompareOp::eLess)
                                       .setDepthBoundsTestEnable(vk::False)
                                       .setMinDepthBounds(0.0f)
                                       .setMaxDepthBounds(1.0f)
                                       .setStencilTestEnable(vk::False)
                                       .setFront({})
                                       .setBack({});

            configInfo.dynamicStateEnables = {vk::DynamicState::eViewport,vk::DynamicState::eScissor};

            configInfo.dynamicStateInfo.setDynamicStates(configInfo.dynamicStateEnables)
                                       .setFlags({});
        };
        void Pipeline::bind(vk::CommandBuffer commandBuffer){
            commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, graphicsPipeline_);
        };
};