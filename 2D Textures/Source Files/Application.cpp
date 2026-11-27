/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Application.cpp
Description : Initialises OpenGL and runs the textured technical demonstration
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Application.h"
#include "TextureLoader.h"
#include <cmath>
#include <filesystem>
#include <iostream>
#include <string>
#include <glfw3.h>

namespace
{
    std::string GetResourcePath(const char* szRelativePath)
    {
        if (std::filesystem::exists(szRelativePath))
        {
            return szRelativePath;
        }

        return std::string("../") + szRelativePath;
    }
}

// Clear the renderer before GLFW removes the OpenGL context
Application::~Application()
{
    Shutdown();
}

// Set up the original window and OpenGL pipeline then load the new texture scene
bool Application::Initialise()
{
    if (glfwInit() == GLFW_FALSE)
    {
        std::cout << "Could not initialise GLFW\n";
        return false;
    }

    // Use the same core profile as the shaders
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, OPENGL_MAJOR_VERSION);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, OPENGL_MINOR_VERSION);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_pWindow = glfwCreateWindow(
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        WINDOW_TITLE,
        nullptr,
        nullptr);

    if (m_pWindow == nullptr)
    {
        std::cout << "Could not create the GLFW window\n";
        return false;
    }

    glfwMakeContextCurrent(m_pWindow);
    glfwSwapInterval(1);

    // Keep this pointer for the resize callback
    glfwSetWindowUserPointer(m_pWindow, this);

    // Initialise OpenGL function pointers
    glewExperimental = GL_TRUE;
    GLenum glewResult = glewInit();

    if (glewResult != GLEW_OK)
    {
        std::cout << "Could not initialise GLEW: "
                  << reinterpret_cast<const char*>(glewGetErrorString(glewResult))
                  << "\n";
        return false;
    }

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    glfwSetFramebufferSizeCallback(m_pWindow, ResizeWindow);

    // Set the blend mode needed by the transparent sprites
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // as per the amazing lecturers feedback, only need to call glClearColor once at the start!!! thank you!
    glClearColor(
        BACKGROUND_RED,
        BACKGROUND_GREEN,
        BACKGROUND_BLUE,
        BACKGROUND_ALPHA);

    // Set the camera up before anything is drawn
    m_camera.Initialise(
        static_cast<float>(WINDOW_WIDTH),
        static_cast<float>(WINDOW_HEIGHT));

    const std::string strVertexShaderPath = GetResourcePath("Shaders/TexturedQuad.vert");
    const std::string strFragmentShaderPath = GetResourcePath("Shaders/TexturedQuad.frag");

    // One quad for all the examples
    if (!m_quadRenderer.Initialise(strVertexShaderPath.c_str(), strFragmentShaderPath.c_str()))
    {
        std::cout << "Could not initialise TexturedQuad shaders\n";
        return false;
    }

    // Spritesheet has 8 columns and 2 rows 16 frames total
    m_spriteAnimation.Initialise(8, 2, 16, 1.0f / 30.0f, 8192, 2048);

    const std::string strSpriteAPath = GetResourcePath("Textures/Sprite_1.png");
    const std::string strSpriteBPath = GetResourcePath("Textures/Sprite_2.png");
    const std::string strSpriteSheetPath = GetResourcePath("Textures/SpriteSheet.png");

    // Load the images
    m_uiSpriteTextureA = TextureLoader::LoadTexture(strSpriteAPath.c_str());
    m_uiSpriteTextureB = TextureLoader::LoadTexture(strSpriteBPath.c_str());
    m_uiSpriteSheetTexture = TextureLoader::LoadTexture(strSpriteSheetPath.c_str(), false);

    if (m_uiSpriteTextureA == 0 || m_uiSpriteTextureB == 0 || m_uiSpriteSheetTexture == 0)
    {
        std::cout << "Failed to load one or more required texture assets\n";
        return false;
    }

    std::cout << "Scene initialised successfully with all demonstration quads\n";
    return true;
}

// Originally handled input and drew the hexagons, now handles input and draws the new scene while updating the camera and animation
void Application::Run()
{
    while (glfwWindowShouldClose(m_pWindow) == GLFW_FALSE)
    {
        glfwPollEvents();
        HandleInput();
        Draw(static_cast<float>(glfwGetTime()));
    }
}

// Keep the view lined up after resizing
void Application::ResizeWindow(
    GLFWwindow* pWindow,
    int iWidth,
    int iHeight)
{
    glViewport(0, 0, iWidth, iHeight);

    Application* pApp = static_cast<Application*>(glfwGetWindowUserPointer(pWindow));
    if (pApp != nullptr)
    {
        pApp->m_camera.SetWindowSize(
            static_cast<float>(iWidth),
            static_cast<float>(iHeight));
    }
}

// Escape closes the window
void Application::HandleInput()
{
    if (glfwGetKey(m_pWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(m_pWindow, GLFW_TRUE);
    }
}

// Draw all the new textures through one camera so they move together
void Application::Draw(float fElapsedTime)
{
    // Clear the old frame
    glClear(GL_COLOR_BUFFER_BIT);

    // Use the same clock for the camera and animation
    m_camera.Update(fElapsedTime);
    m_spriteAnimation.Update(fElapsedTime);

    const glm::mat4& rmatProjection = m_camera.GetProjectionMatrix();
    const glm::mat4& rmatView = m_camera.GetViewMatrix();

    // Two repeats across and two down makes four copies
    m_quadRenderer.Draw(
        rmatProjection,
        rmatView,
        glm::vec3(-360.0f, 130.0f, 0.0f),
        glm::vec3(200.0f, 200.0f, 1.0f),
        0.0f,
        m_uiSpriteTextureA,
        0,
        0.0f,
        glm::vec2(2.0f, 2.0f),
        glm::vec2(0.0f, 0.0f),
        false);

    // Change sin from minus 1 to 1 into the mix range
    float fMixRatio = (std::sin(fElapsedTime * 1.5f) + 1.0f) * 0.5f;
    m_quadRenderer.Draw(
        rmatProjection,
        rmatView,
        glm::vec3(0.0f, 130.0f, 0.0f),
        glm::vec3(220.0f, 220.0f, 1.0f),
        0.0f,
        m_uiSpriteTextureA,
        m_uiSpriteTextureB,
        fMixRatio,
        glm::vec2(1.0f, 1.0f),
        glm::vec2(0.0f, 0.0f),
        false);

    // Flip sprite A horizontally so the it faces the other way
    bool bFlip = (static_cast<int>(fElapsedTime * 1.0f) % 2) == 1;
    m_quadRenderer.Draw(
        rmatProjection,
        rmatView,
        glm::vec3(360.0f, 130.0f, 0.0f),
        glm::vec3(220.0f, 220.0f, 1.0f),
        0.0f,
        m_uiSpriteTextureA,
        0,
        0.0f,
        glm::vec2(1.0f, 1.0f),
        glm::vec2(0.0f, 0.0f),
        bFlip);

    // Draw Sprite B through the shared quad so its alpha channel blends it over the background
    m_quadRenderer.Draw(
        rmatProjection,
        rmatView,
        glm::vec3(-200.0f, -140.0f, 0.0f),
        glm::vec3(220.0f, 220.0f, 1.0f),
        0.0f,
        m_uiSpriteTextureB,
        0,
        0.0f,
        glm::vec2(1.0f, 1.0f),
        glm::vec2(0.0f, 0.0f),
        false);

    // Draw one frame from the sprite sheet at a time to show it animating 
    m_quadRenderer.Draw(
        rmatProjection,
        rmatView,
        glm::vec3(200.0f, -140.0f, 0.0f),
        glm::vec3(220.0f, 220.0f, 1.0f),
        0.0f,
        m_uiSpriteSheetTexture,
        0,
        0.0f,
        m_spriteAnimation.GetUVScale(),
        m_spriteAnimation.GetUVOffset(),
        false);

    glfwSwapBuffers(m_pWindow);
}

// Release the OpenGL data before closing the window
void Application::Shutdown()
{
    if (m_pWindow != nullptr)
    {
        glfwMakeContextCurrent(m_pWindow);

        // Delete textures while the context is still valid
        TextureLoader::DeleteTexture(m_uiSpriteTextureA);
        TextureLoader::DeleteTexture(m_uiSpriteTextureB);
        TextureLoader::DeleteTexture(m_uiSpriteSheetTexture);

        m_quadRenderer.Shutdown();

        glfwDestroyWindow(m_pWindow);
        m_pWindow = nullptr;
    }

    glfwTerminate();
}
