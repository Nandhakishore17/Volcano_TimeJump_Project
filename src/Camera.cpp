#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

static const float PI = 3.1415926535f;

Camera::Camera() {
    position = glm::vec3(0.0f, 180.0f, 450.0f);
    yaw = -90.0f;
    pitch = -25.0f;

    freeMode = false;   
    t = 0.0f;

    BuildDefaultPath();
}

void Camera::BuildDefaultPath() {
    pathPoints.clear();

    pathPoints.push_back(glm::vec3(0.0f, 60.0f, 260.0f));
    pathPoints.push_back(glm::vec3(120.0f, 80.0f, 180.0f));
    pathPoints.push_back(glm::vec3(160.0f, 70.0f, 40.0f));
    pathPoints.push_back(glm::vec3(80.0f, 55.0f, -120.0f));
    pathPoints.push_back(glm::vec3(-80.0f, 65.0f, -160.0f));
    pathPoints.push_back(glm::vec3(-160.0f, 75.0f, 20.0f));
    pathPoints.push_back(glm::vec3(-120.0f, 70.0f, 180.0f));
    pathPoints.push_back(glm::vec3(0.0f, 60.0f, 260.0f));
}

glm::vec3 Camera::GetForwardDirection() const {
    float yawRad = glm::radians(yaw);
    float pitchRad = glm::radians(pitch);

    glm::vec3 forward;
    forward.x = cosf(pitchRad) * sinf(yawRad);
    forward.y = sinf(pitchRad);
    forward.z = cosf(pitchRad) * cosf(yawRad);
    return glm::normalize(forward);
}

void Camera::ProcessKeyboard(bool w, bool s, bool a, bool d, float dt) {
    if (!freeMode) return;

    const float speed = 40.0f;
    glm::vec3 forward = GetForwardDirection();
    glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));

    if (w) position += forward * speed * dt;
    if (s) position -= forward * speed * dt;
    if (a) position -= right * speed * dt;
    if (d) position += right * speed * dt;
}

void Camera::ProcessMouse(float dx, float dy) {
    if (!freeMode) return;

    const float sensitivity = 0.1f;
    yaw += dx * sensitivity;
    pitch -= dy * sensitivity;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
}

void Camera::ToggleMode() {
    freeMode = !freeMode;
}

void Camera::UpdateFreeMode(float /*dt*/) {}

void Camera::UpdateAutoMode(float dt) {
    if (pathPoints.size() < 2) return;

    const float speed = 0.018f;
    t += speed * dt;
    if (t > 1.0f) t -= 1.0f;

    float scaled = t * float(pathPoints.size() - 1);
    int   i0 = int(scaled);
    int   i1 = i0 + 1;
    if (i1 >= int(pathPoints.size())) i1 = int(pathPoints.size()) - 1;

    float localT = scaled - float(i0);

    position = glm::mix(pathPoints[i0], pathPoints[i1], localT);

    glm::vec3 dir = glm::normalize(pathPoints[i1] - position);
    yaw = atan2f(dir.x, dir.z) * 180.0f / PI;
    pitch = asinf(dir.y) * 180.0f / PI;
}

void Camera::Update(float dt)
{
    if (freeMode)
        UpdateFreeMode(dt);
    else
        UpdateAutoMode(dt);

    
    if (position.y < 8.0f)
        position.y = 8.0f;
}

glm::mat4 Camera::GetViewMatrix() const {
    glm::vec3 forward = GetForwardDirection();
    glm::vec3 up(0.0f, 1.0f, 0.0f);
    return glm::lookAt(position, position + forward, up);
}

void Camera::SetPosition(const glm::vec3& p)
{
    position = p;
}