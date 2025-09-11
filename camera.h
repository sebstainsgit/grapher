#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class camera {
public:
    // Parameters
    float yaw;
    float pitch;
    float distance;

    camera(float startYaw = 0.0f, float startPitch = 0.0f, float startDist = 10.0f);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjMatrix(float left, float right, float bottom, float top, float nearPlane = -100.0f, float farPlane = 100.0f) const;

    glm::mat4 getViewFromDirection(int direction);

    void processMouseDrag(double dx, double dy, float sensitivity = 0.3f);
    void processScroll(double yoffset, float zoomSpeed = 1.0f);

private:
    glm::vec3 getCameraPosition() const;
};
