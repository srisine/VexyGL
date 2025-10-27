#include "../../core/playerClass.h"
#include "stb_image.h"

Animation* Player::currentAnim = nullptr;

Player::Player(Physics& phx, glm::vec3& startPos){

	playerBody = phx.cubeColl(startPos, glm::vec3(1,1,1), 0.0f);
	playerBody->setActivationState(DISABLE_DEACTIVATION);


}

void Player::Update(GLFWwindow* window, float dt) {
	animator.UpdateAnimation(dt);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        if (currentAnim != &walk) {
            animator.PlayAnimation(&walk);
            currentAnim = &walk;
        }
    }
    else if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        if (currentAnim != &leftWalk) {
            animator.PlayAnimation(&leftWalk);
            currentAnim = &leftWalk;
        }
    }
    else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        if (currentAnim != &rightWalk) {
            animator.PlayAnimation(&rightWalk);
            currentAnim = &rightWalk;
        }
    }
    else {
        if (currentAnim != &idle) {
            animator.PlayAnimation(&idle);
            currentAnim = &idle;
        }
    }
}


void Player::Render(Shader& defaultShader, Camera& camera, AssimpGLMHelpers& helper, Physics& phx, GLFWwindow* window){
	auto transforms = animator.GetFinalBoneMatrices();
	for (int i = 0; i < transforms.size(); i++) {
	    defaultShader.setMat4("finalBonesMatrices[" + std::to_string(i) + "]", transforms[i]);
	}


        btTransform playerTrans;
        playerBody->getMotionState()->getWorldTransform(playerTrans);
        btVector3 playerpos = playerTrans.getOrigin();

	glm::vec3 playerPos = helper.BtToGlm(playerpos);

	glm::vec3 camPos = playerPos + camera.cameraOffset;

	btVector3 from(playerPos.x, playerPos.y + 1.5f, playerPos.z);  // player head
	btVector3 to(camPos.x, camPos.y, camPos.z);

	btCollisionWorld::ClosestRayResultCallback rayCallback(from, to);
	phx.dynamicsWorld->rayTest(from, to, rayCallback);
	glm::vec3 finalCamPos = camPos;
	if (rayCallback.hasHit()) {
	    btVector3 hitPoint = rayCallback.m_hitPointWorld;
	    btVector3 safePos = hitPoint + (from - hitPoint).normalized() * 0.2f;
	    finalCamPos = glm::vec3(safePos.getX(), safePos.getY(), safePos.getZ());
	}
	camera.cameraPos = finalCamPos;

	glm::vec3 target = playerPos + glm::vec3(0, 1.5f, 0);
	camera.cameraFront = glm::normalize(target - camPos);


	glm::vec3 forwardDir = glm::normalize(glm::vec3(camera.cameraFront.x, 0.0f, camera.cameraFront.z));
	glm::vec3 rightDir   = glm::normalize(glm::cross(forwardDir, glm::vec3(0.0f, 1.0f, 0.0f)));

	float sideFloat = 0.0f;

	glm::vec3 moveDir(0.0f);
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
	    moveDir += forwardDir;
	    sideFloat = 0;
	}
	else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
	    moveDir -= forwardDir;
	    sideFloat = 0;
	}
	else if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
	    moveDir -= rightDir;
	    sideFloat = -90.0f;
	}
	else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
	    moveDir += rightDir;
	    sideFloat = 90.0f;
	}

	static float playerYaw = 0.0f;

	if (glm::length(moveDir) > 0.0f) {
	    moveDir = glm::normalize(moveDir);

	    glm::mat4 model = glm::mat4(1.0f);
	    model = glm::translate(model, glm::vec3(playerpos.getX(), playerpos.getY() - 0.5f, playerpos.getZ()));

	    playerYaw = atan2(moveDir.x, moveDir.z); // yaw in radians

	    btVector3 velocity(moveDir.x * this->speed, playerBody->getLinearVelocity().getY(), moveDir.z * this->speed);
	    playerBody->setLinearVelocity(velocity);
	}
	else {
	    btVector3 velocity = playerBody->getLinearVelocity();
	    playerBody->setLinearVelocity(btVector3(0, velocity.getY(), 0));

	}

	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(playerpos.getX(), playerpos.getY() - 0.5f, playerpos.getZ()));
	model = glm::rotate(model, playerYaw, glm::vec3(0.0f, 1.0f, 0.0f)); // stick with last facing dir
	model = glm::rotate(model, sideFloat, glm::vec3(0,1,0));
	defaultShader.setMat4("model", model);

        player.Draw(defaultShader);

}
