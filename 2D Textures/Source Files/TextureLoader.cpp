/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : TextureLoader.cpp
Description : Image loading and texture param configuration
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "TextureLoader.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <iostream>

// Load an image and make the texture the quad can use
GLuint TextureLoader::LoadTexture(const char* szFilename, bool bRepeat)
{
    // Flip it once here so it is the right way up on the quad
    stbi_set_flip_vertically_on_load(true);

    int iWidth = 0;
    int iHeight = 0;
    int iChannels = 0;

    unsigned char* pImageData = stbi_load(szFilename, &iWidth, &iHeight, &iChannels, 0);

    if (pImageData == nullptr)
    {
        std::cout << "Could not load image file: " << szFilename << "\n";
        return 0;
    }

    // Keep the alpha channel so transparent parts of the sprites still blend
    GLenum format = GL_RGB;
    if (iChannels == 4)
    {
        format = GL_RGBA;
    }
    else if (iChannels == 1)
    {
        format = GL_RED;
    }

    GLuint uiTextureId = 0;
    glGenTextures(1, &uiTextureId);
    glBindTexture(GL_TEXTURE_2D, uiTextureId);

    // Repeat the texture used for tiling but keep the sheet inside its own edges
    GLenum wrapMode = bRepeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);

    // Mipmaps make smaller textures smoother but can blend nearby sheet frames
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
        bRepeat ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Upload the image once and only build mipmaps for the tiled texture
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        static_cast<GLint>(format),
        iWidth,
        iHeight,
        0,
        format,
        GL_UNSIGNED_BYTE,
        pImageData);
    if (bRepeat)
    {
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    // The GPU has the image now so the temporary copy can get get lost!
    stbi_image_free(pImageData);
    glBindTexture(GL_TEXTURE_2D, 0);

    return uiTextureId;
}

// Delete the texture when the app closes
void TextureLoader::DeleteTexture(GLuint& ruiTexture)
{
    if (ruiTexture != 0)
    {
        glDeleteTextures(1, &ruiTexture);
        ruiTexture = 0;
    }
}