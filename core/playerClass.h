#pragma once

#include "physics.h"
#include "animator.h"
#include "animation.h"
#include "Model.h"
#include "Camera.h"
#include "window.h"
#include "stb_image.h"

#include <string>

class Player {
public:
    float speed = 2.0f;
    float rotVal = 0.0f;

    btRigidBody* playerBody;
    static Animation* currentAnim;  // declared only

    Player(Physics& phx, glm::vec3& startPos);

    void Update(GLFWwindow* window, float dt);
    void Render(Shader& defaultShader, Camera& camera, AssimpGLMHelpers& helper, Physics& phx, GLFWwindow* window);

private:
    Model player{"../../Models/player/untitled.gltf"};
    Animation walk{"../../animations/walk.gltf", &player};
    Animation idle{"../../animations/idle.gltf", &player};
    Animation leftWalk{"../../animations/left.gltf", &player};
    Animation rightWalk{"../../animations/right.gltf", &player};
    Animator animator{&idle}; // start with idle animation
};

