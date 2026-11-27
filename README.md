# OpenGL 2D Texture & Sprite Animator (C++ / OpenGL)

A C++ / OpenGL graphics programming project demonstrating 2D texture mapping, UV tiling, shader-based sprite blending, alpha transparency, spritesheet animation, and an animated orthographic camera.

## What It Demonstrates
- **Top-Left Quad:** 2×2 UV-tiled texture sampling.
- **Top-Middle Quad:** Real-time sine-wave blending between two textures in the fragment shader.
- **Top-Right Quad:** Periodic horizontal UV flipping every second.
- **Bottom-Left Quad:** Alpha-blended transparent sprite rendering over a background.
- **Bottom-Right Quad:** 30 FPS spritesheet animation cycling through an 8×2 (16-frame) grid.
- **Orthographic Camera:** Automated horizontal camera pan shared across all rendered quads.

## Tech Stack
- **Language:** C++
- **Graphics:** OpenGL, GLSL Shaders (`Shaders/`)
- **Libraries:** GLEW, GLFW, GLM, `stb_image`

## Controls
- `Esc` — Close the program

## Building & Running
Open `2D Textures.sln` in **Visual Studio** (C++ / MSVC) and build & run (`x64`).
