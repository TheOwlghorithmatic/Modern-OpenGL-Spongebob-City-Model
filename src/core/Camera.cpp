#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(pos, pos + front, up);
}

void Camera::processMouse(float xoffset, float yoffset) {
    yaw   += xoffset * sensitivity;
    pitch += yoffset * sensitivity;
    pitch = std::clamp(pitch, -89.0f, 89.0f);
    updateVectors();
}

void Camera::moveForward(float dt) {
    pos += front * speed * dt;
}

void Camera::moveRight(float dt) {
    glm::vec3 right = glm::normalize(glm::cross(front, up));
    pos += right * speed * dt;
}

void Camera::moveUp(float dt) {
    pos += up * speed * dt;
}

void Camera::updateVectors() {
    glm::vec3 dir;
    dir.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    dir.y = sin(glm::radians(pitch));
    dir.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(dir);
}