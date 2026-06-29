#pragma once
#include <glm/glm.hpp>
#include <vector>

class Camera {
public:
    Camera();

    
    void Update(float dt);

    
    void ProcessKeyboard(bool w, bool s, bool a, bool d, float dt);
    void ProcessMouse(float dx, float dy);

  
    void ToggleMode();

    
    glm::mat4 GetViewMatrix() const;

    
    glm::vec3 GetPosition() const { return position; }

    void SetPosition(const glm::vec3& p);

    
    bool IsFreeMode() const { return freeMode; }

private:
    
    void UpdateFreeMode(float dt);
    void UpdateAutoMode(float dt);
    void BuildDefaultPath();
    glm::vec3 GetForwardDirection() const;

private:
    
    glm::vec3 position;
    float yaw, pitch;

    
    bool freeMode;
    float t;        

    
    std::vector<glm::vec3> pathPoints;
};

