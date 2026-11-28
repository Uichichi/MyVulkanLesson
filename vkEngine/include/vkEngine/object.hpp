#pragma once

#include <glm/ext/matrix_transform.hpp>

#include "vkEngine/model.hpp"

#include <memory>

namespace vkEG {
    class Object{
        /*
        struct TransForm2dComponent{
            glm::vec2 transLation{};
            glm::vec2 scale{1.f,1.f};
            float rotation;
            
            //以列为参数来初始化
                mat2{{1,2},{3,4}} == [1 3
                                      2 4]
                
            glm::mat2 mat2(){
                const float s =glm::sin(rotation);
                const float c =glm::cos(rotation);
                //以列为参数来初始化
                glm::mat2 roMatrix{{c,s},{-s,c}};
                glm::mat2 scaleMat{{scale.x,.0f},{.0f,scale.y}};

                return roMatrix * scaleMat;
            }
        };
        */  
        struct TransFormComponent{
            glm::vec3 transLation{};
            glm::vec3 scale{1.f,1.f,1.f};
            glm::vec3 rotation{};

            glm::mat4 mat4(){
                //构建平移矩阵
                auto transform = glm::translate(glm::mat4{1.f}, transLation);

                //yzx欧拉角
                transform = glm::rotate(transform, rotation.y, {0.f,1.f,0.f});
                transform = glm::rotate(transform, rotation.z, {1.f,0.f,0.f});
                transform = glm::rotate(transform, rotation.x, {0.f,0.f,1.f});

                transform = glm::scale(transform, scale);

                return transform;
            };
        };    
        public:
            using id_t = unsigned int;

            static Object createObject(){
                static id_t currentId = 0;
                return Object{currentId++};
            };

            Object(const Object&) = delete;
            Object& operator=(const Object&) = delete;
            Object(Object&&) = default;
            Object& operator=(Object&&) = default;

            id_t getId(){return id_;}

            std::shared_ptr<Model> model_{};
            glm::vec3 color_{};
            TransFormComponent transform_{};
        private:
        Object(id_t objId) : id_{objId}{

        };    
        
        id_t id_;

    };
}