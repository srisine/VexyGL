#ifndef TEXTURE_CLASS_H
#define TEXTURE_CLASS_H
#pragma once

#include<glad/glad.h>
#include<stb_image.h>

#include"shaderClass.h"

#include <vector>

class GLTexture
{
// inside GLTexture class
public:
    unsigned int ID = 0;
    GLenum type;
    unsigned int unit = 0; // texture unit index

    GLTexture(const char* imagePath, GLenum texType, GLuint slot, GLenum format, GLenum pixelType);
    void Bind() const;
    void Unbind() const;
    void Delete();



};

#endif

