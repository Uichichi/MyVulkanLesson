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
            glm::vec3 translation{};
            glm::vec3 scale{1.f,1.f,1.f};
            glm::vec3 rotation{};

            glm::mat4 mat4(){
                const float c3 = glm::cos(rotation.z);
                const float s3 = glm::sin(rotation.z);
                const float c2 = glm::cos(rotation.x);
                const float s2 = glm::sin(rotation.x);
                const float c1 = glm::cos(rotation.y);
                const float s1 = glm::sin(rotation.y);
                return glm::mat4{
                {scale.x * (c1 * c3 + s1 * s2 * s3),scale.x * (c2 * s3),scale.x * (c1 * s2 * s3 - c3 * s1),0.0f,},
                {scale.y * (c3 * s1 * s2 - c1 * s3),scale.y * (c2 * c3),scale.y * (c1 * c3 * s2 + s1 * s3),0.0f,},
                {scale.z * (c2 * s1),scale.z * (-s2),scale.z * (c1 * c2),0.0f,},{translation.x, translation.y, translation.z, 1.0f}};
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