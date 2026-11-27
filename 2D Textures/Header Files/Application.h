/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Application.h
Description : Window setup and scene control for the textures, the animation and camera
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include <glew.h>

#include "Camera.h"
#include "SpriteAnimation.h"
#include "TexturedQuad.h"

struct GLFWwindow;

// The application class still manages the window from the first assignment and now runs the texture scene instead of the hexagons
class Application
{
public:
    Application() = default;
    ~Application();

    bool Initialise();
    void Run();

private:
    // Window size and OpenGL version
    static constexpr int WINDOW_WIDTH = 1280;
    static constexpr int WINDOW_HEIGHT = 720;
    static constexpr int OPENGL_MAJOR_VERSION = 4;
    static constexpr int OPENGL_MINOR_VERSION = 6;
    static constexpr char WINDOW_TITLE[] = "GD1P04 - Textures, Animation & Orthographic Camera";

    // Clear colour used behind all the textures
    static constexpr float BACKGROUND_RED = 0.12f;
    static constexpr float BACKGROUND_GREEN = 0.14f;
    static constexpr float BACKGROUND_BLUE = 0.18f;
    static constexpr float BACKGROUND_ALPHA = 1.0f;

    // Window controls and drawing functions
    static void ResizeWindow(
        GLFWwindow* pWindow,
        int iWidth,
        int iHeight);

    void HandleInput();
    void Draw(float fElapsedTime);
    void Shutdown();

    GLFWwindow* m_pWindow = nullptr;

    // The new scene systems
    Camera m_camera;
    TexturedQuad m_quadRenderer;
    SpriteAnimation m_spriteAnimation;

    // and the textures used by the different examples
    GLuint m_uiSpriteTextureA = 0;
    GLuint m_uiSpriteTextureB = 0;
    GLuint m_uiSpriteSheetTexture = 0;
};