#ifndef SPRITE_H
#define SPRITE_H

#include <glm/glm.hpp>
#include "GLTexture.h"
#include "ShaderClass.h"

class Sprite {
public:
    Sprite(const char* file, int cols, int rows, float frameTime,
           GLenum texType = GL_TEXTURE_2D, GLenum slot = GL_TEXTURE0,
           GLenum format = GL_RGBA, GLenum pixelType = GL_UNSIGNED_BYTE);

    void update(float deltaTime);
    void bind();
    void setUniforms(Shader& shader, const char* scaleName = "uvScale", const char* offsetName = "uvOffset");

private:
    GLTexture texture;
    int cols, rows, totalFrames;
    float frameTime;     // how long each frame lasts
    float animTime;      // running animation time
    int currentFrame;
};

#endif

