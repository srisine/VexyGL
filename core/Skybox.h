#ifndef SKYBOX_H
#define SKYBOX_H

#include<glad/glad.h>
#include <GLFW/glfw3.h>
#include<stb_image.h>

#include"ShaderClass.h"
#include"Camera.h"

#include <vector>

static float skyboxVertices[] =
{
    //   Coordinates
    -1.0f, -1.0f,  1.0f,//        7--------6
     1.0f, -1.0f,  1.0f,//       /|       /|
     1.0f, -1.0f, -1.0f,//      4--------5 |
    -1.0f, -1.0f, -1.0f,//      | |      | |
    -1.0f,  1.0f,  1.0f,//      | 3------|-2
     1.0f,  1.0f,  1.0f,//      |/       |/
     1.0f,  1.0f, -1.0f,//      0--------1
    -1.0f,  1.0f, -1.0f
};

static unsigned int skyboxIndices[] =
{
    // Right
    1, 2, 6,
    6, 5, 1,
    // Left
    0, 4, 7,
    7, 3, 0,
    // Top
    4, 5, 6,
    6, 7, 4,
    // Bottom
    0, 3, 2,
    2, 1, 0,
    // Back
    0, 1, 5,
    5, 4, 0,
    // Front
    3, 7, 6,
    6, 2, 3
};

class Skybox {
public:

	glm::vec3 nightColor   = glm::vec3(0.05f, 0.05f, 0.2f);
	glm::vec3 sunriseColor = glm::vec3(1.0f, 0.6f, 0.3f);
	glm::vec3 dayColor     = glm::vec3(1.0f, 1.0f, 0.9f);
	glm::vec3 sunsetColor  = glm::vec3(1.0f, 0.4f, 0.2f);

	glm::vec4 lightColor = glm::vec4(1.0f);

	float cycleTime = 480.0f; //in seconds i.e. 120s = 2mins
	float t = 0.0f; //TIME OF DAY
	float blend;
	unsigned int skyboxVAO, skyboxVBO, skyboxEBO;

	Skybox(Shader& skyboxShader);
    void RenderSkybox(Shader& skyboxShader, Camera& camera, float SCR_HEIGHT, float SCR_WIDTH, float angRot);
	void BindSkybox();

private:
	unsigned int skyBoxDayID, skyBoxNightID, skyBoxSetID, skyBoxRiseID;
	unsigned int LoadCubemap(std::string faces[6]);
};

#endif
