/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Camera.h
Description : An orthographic camera to control the view and projection matrices
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include <glm/glm.hpp>

// New camera class stores the view for the new scene so every texture example moves together
class Camera
{
public:
    Camera() = default;
    ~Camera() = default;

    void Initialise(float fWindowWidth, float fWindowHeight);
    void Update(float fElapsedTime);
    void SetWindowSize(float fNewWidth, float fNewHeight);
    const glm::mat4& GetViewMatrix() const;
    const glm::mat4& GetProjectionMatrix() const;
    const glm::vec3& GetPosition() const;

private:
    void CalculateViewMatrix();
    void CalculateProjectionMatrix();

    // Where the camera is and which way it looks
    glm::vec3 m_v3Position = glm::vec3(0.0f, 0.0f, 3.0f);
    glm::vec3 m_v3LookDirection = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 m_v3UpDirection = glm::vec3(0.0f, 1.0f, 0.0f);

    // Matrices sent to the textured quads
    glm::mat4 m_mat4View = glm::mat4(1.0f);
    glm::mat4 m_mat4Projection = glm::mat4(1.0f);

    // Window size used to keep the camera view the right size
    float m_fWindowWidth = 1280.0f;
    float m_fWindowHeight = 720.0f;

    // Values for the  camera sway
    const float m_fBasePositionX = 0.0f;
    const float m_fOscillationSpeed = 0.8f;
    const float m_fOscillationDistance = 60.0f;
};