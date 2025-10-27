#include "../../core/sprite.h"
#include "stb_image.h"

Sprite::Sprite(const char* file, int cols, int rows, float frameTime,
               GLenum texType, GLenum slot, GLenum format, GLenum pixelType)
    : texture(file, texType, slot, format, pixelType),
      cols(cols), rows(rows), frameTime(frameTime),
      animTime(0.0f), currentFrame(0) 
{
    totalFrames = cols * rows;
}

void Sprite::update(float deltaTime) {
    animTime += deltaTime;
    currentFrame = static_cast<int>(animTime / frameTime) % totalFrames;
}

void Sprite::bind() {
    texture.Bind();
}

void Sprite::setUniforms(Shader& shader, const char* scaleName, const char* offsetName) {
    int frameX = currentFrame % cols;
    int frameY = currentFrame / cols;

    glm::vec2 uvScale(1.0f / cols, 1.0f / rows);
    glm::vec2 uvOffset(frameX * uvScale.x, frameY * uvScale.y);

    shader.setVec2(scaleName, uvScale);
    shader.setVec2(offsetName, uvOffset);
}

