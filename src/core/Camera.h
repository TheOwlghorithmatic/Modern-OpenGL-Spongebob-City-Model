#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    glm::vec3 pos   = glm::vec3(0.0f, 3.0f, 10.0f);
    glm::vec3 front = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 up    = glm::vec3(0.0f, 1.0f, 0.0f);

    float yaw   = -90.0f;
    float pitch = -10.0f;
    float speed = 8.0f;
    float sensitivity = 0.12f;

    glm::mat4 getViewMatrix() const;
    void processMouse(float xoffset, float yoffset);
    void moveForward(float dt);
    void moveRight(float dt);
    void moveUp(float dt);

private:
    void updateVectors();
};