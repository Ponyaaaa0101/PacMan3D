#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class ThirdPersonCamera {
public:
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    float Distance;
    float Height;

    ThirdPersonCamera(glm::vec3 startPos) {
        Distance = 6.0f;
        Height = 14.0f;
        Up = glm::vec3(0.0f, 1.0f, 0.0f);
        updateCamera(startPos);
    }

    void updateCamera(glm::vec3 targetPos) {
        Position = targetPos + glm::vec3(0.0f, Height, Distance);
        Front = glm::normalize(targetPos - Position);
    }

    glm::mat4 GetViewMatrix(glm::vec3 targetPos) {
        updateCamera(targetPos);
        return glm::lookAt(Position, targetPos, Up);
    }
};