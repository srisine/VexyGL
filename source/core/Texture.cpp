// Texture.cpp
#define STB_IMAGE_IMPLEMENTATION
#include "../../core/GLTexture.h"
//#include <stb_image.h>
#include <iostream>

GLTexture::GLTexture(const char* image, GLenum texType, GLenum slot, GLenum format, GLenum pixelType)
{
    type = texType;
    unit = slot; // store the unit index so Bind() can activate it

    int widthImg = 0, heightImg = 0, numColCh = 0;
    unsigned char* bytes = stbi_load(image, &widthImg, &heightImg, &numColCh, 0);

    if (!bytes) {
        std::cerr << "[GLTexture] Failed to load image: " << image << std::endl;
        ID = 0;
        return;
    }

    std::cout << "[GLTexture] Loaded: " << image
              << " (" << widthImg << "x" << heightImg
              << ", channels=" << numColCh << ") -> unit " << slot << std::endl;

    glGenTextures(1, &ID);

    // Activate the correct texture unit
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(texType, ID);

    // Filtering & wrap
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Choose internal format based on channels (safe)
    GLenum srcFormat = (numColCh == 4 ? GL_RGBA : (numColCh == 3 ? GL_RGB : GL_RED));
    GLenum internalFormat = srcFormat; // use same for internal and source in most cases

    // Upload
    glTexImage2D(texType, 0, internalFormat, widthImg, heightImg, 0, srcFormat, pixelType, bytes);
    glGenerateMipmap(texType);

    stbi_image_free(bytes);

    // Unbind from the active unit
    glBindTexture(texType, 0);
    glActiveTexture(GL_TEXTURE0); // optional: restore default
}

void GLTexture::Bind() const
{
    if (ID == 0) return;
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(type, ID);
}

void GLTexture::Unbind() const
{
    glBindTexture(type, 0);
}

void GLTexture::Delete()
{
    if (ID) {
        glDeleteTextures(1, &ID);
        ID = 0;
    }
}

