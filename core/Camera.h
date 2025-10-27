#ifndef CAMERA_H
#define CAMERA_H

#define GLM_ENABLE_EXPERIMENTAL

#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<glm/gtx/rotate_vector.hpp>
#include<glm/gtx/vector_angle.hpp>

#include <iostream>

#include"ShaderClass.h"

class Camera {
public:

	glm::vec3 cameraPos = glm::vec3(0.0f, 25.0f, 0.0f);
	glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);

	glm::vec3 forward = glm::normalize(glm::vec3(cameraFront.x, 0, cameraFront.z));
	glm::vec3 right   = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));
	glm::vec3 cameraUp      = glm::vec3(0, 1, 0);


	glm::vec3 cameraOffset = glm::vec3(0.0f, 5.0f, 10.0f);

	bool isLocked = true;

	bool firstMouse = true;
	float yaw = -90.0f;	// yaw is initialized to -90.0 degrees since a yaw of 0.0 results in a direction vector pointing to the right so we initially rotate a bit to the left.
	float pitch = 0.0f;
	float lastX = 800.0f / 2.0;
	float lastY = 600.0 / 2.0;
	float fov = 45.0f;

	int width;
	int height;

	float speed = 1.0f;
	float sensitivity = 100.0f;

	Camera(int width, int height, glm::vec3 cameraPos);

	void Matrix(float FOVdeg, float nearPlane, float farPlane, Shader& shaderProgram, float scrWidth, float scrHeight);

	void Inputs(GLFWwindow* window, float deltaTime);

	void mouse_callback(GLFWwindow* window, double xpos, double ypos, bool isLocked);

	glm::mat4 GetViewMatrix();

	void lockInp(GLFWwindow* window);

};

#endif

