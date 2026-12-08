#include "vkEngine/newapp.hpp"
#include "vkEngine/model.hpp"
#include "vkEngine/object.hpp"
#include "vkEngine/simple_rendersystem.hpp"
#include "vkEngine/camera.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_Z_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <memory>
#include <vector>



namespace vkEG {
    NewApp::NewApp(){
        loadObjects();
    }

    NewApp::~NewApp(){}
    void NewApp::run(){
        SimpleRendersystem simpleRendersystem{appDevice,appRenderer.getSwapchainRenderPass()};
        Camera camera{};
        
        //camera.setViewDirection(glm::vec3(0.f), glm::vec3(0.5f,0.f,1.f));
        camera.setViewTarget(glm::vec3(-1.f,-2.f,2.f), glm::vec3(0.f,0.f,2.5f));

        while (!appWindow.shouldClose()) {
            glfwPollEvents();
            float aspect = appRenderer.getAspectRatio();
            //camera.setOrthographicProjection(-aspect, aspect, -1, 1, -1, 1);
            camera.setPerspectiveProjection(glm::radians(50.f), aspect, .1f, 10.f);

            if(auto commandBuffer = appRenderer.beginFrame()){
                appRenderer.beginSwapchainRenderPass(commandBuffer);
                simpleRendersystem.renderObjects(commandBuffer, appObjects,camera);
                appRenderer.endSwapchainRenderPass(commandBuffer);
                appRenderer.endFrame();
            }
        }
        appDevice.device().waitIdle();
    };

    std::unique_ptr<Model> createCubeModel(Device& device, glm::vec3 offset) {
        std::vector<Model::Vertex> vertices{
        // left face (white)
    {{-.5f, -.5f, -.5f}, {.9f, .9f, .9f}},
    {{-.5f, .5f, .5f}, {.9f, .9f, .9f}},
    {{-.5f, -.5f, .5f}, {.9f, .9f, .9f}},
    {{-.5f, -.5f, -.5f}, {.9f, .9f, .9f}},
    {{-.5f, .5f, -.5f}, {.9f, .9f, .9f}},
    {{-.5f, .5f, .5f}, {.9f, .9f, .9f}},

        // right face (yellow)
    {{.5f, -.5f, -.5f}, {.8f, .8f, .1f}},
    {{.5f, .5f, .5f}, {.8f, .8f, .1f}},
    {{.5f, -.5f, .5f}, {.8f, .8f, .1f}},
    {{.5f, -.5f, -.5f}, {.8f, .8f, .1f}},
   {{.5f, .5f, -.5f}, {.8f, .8f, .1f}},
   {{.5f, .5f, .5f}, {.8f, .8f, .1f}},

        // top face (orange, remember y axis points down)
   {{-.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
   {{.5f, -.5f, .5f}, {.9f, .6f, .1f}},
   {{-.5f, -.5f, .5f}, {.9f, .6f, .1f}},
   {{-.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
   {{.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
   {{.5f, -.5f, .5f}, {.9f, .6f, .1f}},

        // bottom face (red)
   {{-.5f, .5f, -.5f}, {.8f, .1f, .1f}},
   {{.5f, .5f, .5f}, {.8f, .1f, .1f}},
   {{-.5f, .5f, .5f}, {.8f, .1f, .1f}},
   {{-.5f, .5f, -.5f}, {.8f, .1f, .1f}},
   {{.5f, .5f, -.5f}, {.8f, .1f, .1f}},
   {{.5f, .5f, .5f}, {.8f, .1f, .1f}},

        // nose face (blue)
   {{-.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
   {{.5f, .5f, 0.5f}, {.1f, .1f, .8f}},
   {{-.5f, .5f, 0.5f}, {.1f, .1f, .8f}},
   {{-.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
   {{.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
   {{.5f, .5f, 0.5f}, {.1f, .1f, .8f}},

        // tail face (green)
   {{-.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
   {{.5f, .5f, -0.5f}, {.1f, .8f, .1f}},
   {{-.5f, .5f, -0.5f}, {.1f, .8f, .1f}},
   {{-.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
   {{.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
   {{.5f, .5f, -0.5f}, {.1f, .8f, .1f}},

    };
    for(auto& v : vertices){
        v.position += offset;
    }
    return std::make_unique<Model>(device, vertices);
}

    void NewApp::loadObjects(){
        std::shared_ptr<Model> model = createCubeModel(appDevice, {.0f,.0f,.0f});

        auto cube = Object::createObject();
        cube.model_ = model;
        cube.transform_.translation = {.0f,.0f,2.5f};
        cube.transform_.scale = {.5f,.5f,.5f};

        appObjects.push_back(std::move(cube));
    };

}