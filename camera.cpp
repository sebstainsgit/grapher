#include "camera.h"
#include <cmath>

camera::camera(float startYaw, float startPitch, float startDist)
    : yaw(startYaw), pitch(startPitch), distance(startDist) {
}

glm::mat4 camera::getViewMatrix() const {
    glm::vec3 camPos = getCameraPosition();
    glm::vec3 target(0.0f, 0.0f, 0.0f);
    glm::vec3 up(0.0f, 1.0f, 0.0f);

    return glm::lookAt(camPos, target, up);
}


glm::mat4 camera::getProjMatrix(float left, float right, float bottom, float top, float nearPlane, float farPlane) const {
    return glm::ortho(left, right, bottom, top, nearPlane, farPlane);
}

void camera::processMouseDrag(double dx, double dy, float sensitivity) {
    pitch += static_cast<float>(dy) * sensitivity;
    yaw += static_cast<float>(dx) * sensitivity;

    if (pitch > 89.0f)  pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

}

void camera::processScroll(double yoffset, float zoomSpeed) {
    distance -= static_cast<float>(yoffset) * zoomSpeed;
    // prevent flipping through origin
    if (distance < 1.0f) distance = 1.0f;
}

glm::vec3 camera::getCameraPosition() const {
    float radPitch = glm::radians(pitch);
    float radYaw = glm::radians(yaw);

    glm::vec3 pos;
    pos.x = distance * cos(radPitch) * cos(radYaw);
    pos.y = distance * sin(radPitch);
    pos.z = distance * cos(radPitch) * sin(radYaw);
    return pos;
}


//0 is x, 1 is from y and 2 is from z
glm::mat4 camera::getViewFromDirection(int direction) {
    glm::vec3 target(0.0f, 0.0f, 0.0f); // always look at origin
    glm::vec3 pos;
    glm::vec3 up(0.0f, 1.0f, 0.0f);


    switch (direction) {
    case 0: //fom +x axis
        yaw = 0;
        pitch = 0;
        pos = glm::vec3(10.0f, 0.0f, 0.0f);
        up = glm::vec3(0.0f, 1.0f, 0.0f);
        break;
    case 1: //from +y axis
        yaw = 0;
        pitch = 90;
        pos = glm::vec3(0.0f, 10.0f, 0.0f);
        up = glm::vec3(0.0f, 0.0f, -1.0f);
        break;
    case 2: //from +z axis
        yaw = 90;
        pitch = 0;
        pos = glm::vec3(0.0f, 0.0f, 10.0f);
        up = glm::vec3(0.0f, 1.0f, 0.0f);
        break;
    default: // identity if unknown
        return glm::mat4(1.0f);
    }

    return glm::lookAt(pos, target, up);
}
