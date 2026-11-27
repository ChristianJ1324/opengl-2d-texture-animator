/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Camera.cpp
Description : Camera matrix calculation and the time based oscillation
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Camera.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

// Set up one camera for the whole texture scene
void Camera::Initialise(float fWindowWidth, float fWindowHeight)
{
    m_fWindowWidth = fWindowWidth;
    m_fWindowHeight = fWindowHeight;

    m_v3Position = glm::vec3(m_fBasePositionX, 0.0f, 3.0f);
    m_v3LookDirection = glm::vec3(0.0f, 0.0f, -1.0f);
    m_v3UpDirection = glm::vec3(0.0f, 1.0f, 0.0f);

    CalculateProjectionMatrix();
    CalculateViewMatrix();
}

// Update the cameras position
void Camera::Update(float fElapsedTime)
{
    // used sin to make the turn around smooth
    m_v3Position.x = m_fBasePositionX + (std::sin(fElapsedTime * m_fOscillationSpeed) * m_fOscillationDistance);
    CalculateViewMatrix();
}

// Update the projection when the window changes size so the scene still fits
void Camera::SetWindowSize(float fNewWidth, float fNewHeight)
{
    if (fNewWidth > 0.0f && fNewHeight > 0.0f)
    {
        m_fWindowWidth = fNewWidth;
        m_fWindowHeight = fNewHeight;
        CalculateProjectionMatrix();
    }
}

// Look a step ahead using the position and direction stored above
void Camera::CalculateViewMatrix()
{
    glm::vec3 v3Target = m_v3Position + m_v3LookDirection;
    m_mat4View = glm::lookAt(m_v3Position, v3Target, m_v3UpDirection);
}

// Use the window size as the coordinate space for the examples
void Camera::CalculateProjectionMatrix()
{
    const float fHalfWidth = m_fWindowWidth * 0.5f;
    const float fHalfHeight = m_fWindowHeight * 0.5f;
    const float fNearPlane = 0.1f;
    const float fFarPlane = 100.0f;

    m_mat4Projection = glm::ortho(
        -fHalfWidth,
        fHalfWidth,
        -fHalfHeight,
        fHalfHeight,
        fNearPlane,
        fFarPlane);
}

const glm::mat4& Camera::GetViewMatrix() const
{
    return m_mat4View;
}

const glm::mat4& Camera::GetProjectionMatrix() const
{
    return m_mat4Projection;
}

const glm::vec3& Camera::GetPosition() const
{
    return m_v3Position;
}