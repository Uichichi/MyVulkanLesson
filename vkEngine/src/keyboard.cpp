#include "vkEngine/keyboard.hpp"
#include "GLFW/glfw3.h"
#include "glm/common.hpp"
#include "glm/geometric.hpp"
#include "glm/gtc/constants.hpp"
#include <limits>

namespace vkEG {
    void Keyboard::moveInPlaneXZ(GLFWwindow* window,float dt,Object& object){
        glm::vec3 rotate{0};
        if (glfwGetKey(window, keys_.lookRight) == GLFW_PRESS) {rotate.y += 1.f;};
        if (glfwGetKey(window, keys_.lookLeft) == GLFW_PRESS) {rotate.y -= 1.f;};
        if (glfwGetKey(window, keys_.lookUp) == GLFW_PRESS) {rotate.x += 1.f;};
        if (glfwGetKey(window, keys_.lookDown) == GLFW_PRESS) {rotate.x -= 1.f;};
        //检查是否非零
        if (glm::dot(rotate,rotate) > std::numeric_limits<float>::epsilon()){
            object.transform_.rotation += lookSpeed * dt * glm::normalize(rotate);
        }
        //防止物体翻转
        object.transform_.rotation.x = glm::clamp(object.transform_.rotation.x,-1.5f,1.5f);
        object.transform_.rotation.y = glm::mod(object.transform_.rotation.y,glm::two_pi<float>());

        float yaw = object.transform_.rotation.y;
        const glm::vec3 forwardDir{sin(yaw),0.f,cos(yaw)};
        const glm::vec3 rightDir{forwardDir.z,0.f,-forwardDir.x};
        const glm::vec3 upDir{0.f,-1.f,0.f};

        glm::vec3 moveDir{0.f};
        if (glfwGetKey(window, keys_.moveForward) == GLFW_PRESS) {moveDir += forwardDir;};
        if (glfwGetKey(window, keys_.moveBackward) == GLFW_PRESS) {moveDir -= forwardDir;};
        if (glfwGetKey(window, keys_.moveRight) == GLFW_PRESS) {moveDir += rightDir;};
        if (glfwGetKey(window, keys_.moveLeft) == GLFW_PRESS) {moveDir -= rightDir;};
        if (glfwGetKey(window, keys_.moveUp) == GLFW_PRESS) {moveDir += upDir;};
        if (glfwGetKey(window, keys_.moveDown) == GLFW_PRESS) {moveDir -= upDir;};

        if (glm::dot(moveDir,moveDir) > std::numeric_limits<float>::epsilon()){
            object.transform_.translation += moveSpeed * dt * glm::normalize(moveDir);
        }
    };
}