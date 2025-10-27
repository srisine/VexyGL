#include <glad/glad.h>
#include<glm/glm.hpp>

#include "../core/window.h"
#include "../core/Camera.h"
#include "../core/GUI.h"
#include "../core/VAO.h"
#include "../core/VBO.h"
#include "../core/GLTexture.h"
#include "../core/ShaderClass.h"
#include "../core/verts.h"
#include "../core/chunk.h"

#include <iostream>
#include <vector>

void mouse_callback(GLFWwindow* window, double xpos, double ypos);

const unsigned int SCR_WIDTH = 1080;
const unsigned int SCR_HEIGHT = 720;

Camera camera(SCR_WIDTH, SCR_HEIGHT, glm::vec3(0.0f, 5.0f, 0.0f));

int main()
{

	Window window("Vexy Engine" ,SCR_WIDTH, SCR_HEIGHT);

	glfwSetCursorPosCallback(window.window, mouse_callback);
    	glfwSetInputMode(window.window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	GUI gui(window.window);

	Shader defaultShader("../../Shaders/default.vert", "../../Shaders/default.frag");

	VAO cubeVAO;
	VBO cubeVBO(vertices, sizeof(vertices));

	cubeVAO.Bind();
	cubeVBO.Bind();

	cubeVAO.LinkAttrib(cubeVBO, 0, 3, GL_FLOAT, 8 * sizeof(float), (void*)0);
	cubeVAO.LinkAttrib(cubeVBO, 3, 3, GL_FLOAT, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	cubeVAO.LinkAttrib(cubeVBO, 1, 2, GL_FLOAT, 8 * sizeof(float), (void*)(6 * sizeof(float)));

	GLTexture cubeTexture("../../assets/textures/dirt.png", GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE);
	cubeTexture.Bind();
	defaultShader.setInt("texture1", 0);

	std::unordered_map<glm::ivec3, Chunk, ivec3Hash> loadedChunks;
	std::vector<glm::mat4> instModels;

	int MAX_INSTS = 300000;
	VBO instanceVBO(nullptr, sizeof(glm::mat4) * MAX_INSTS);

	cubeVAO.Bind();
	instanceVBO.Bind();
	for (int i = 0; i < 4; i++) {
	    cubeVAO.LinkAttrib(instanceVBO, 2 + i, 4, GL_FLOAT, sizeof(glm::mat4), (void*)(sizeof(float) * i * 4));
	    glVertexAttribDivisor(2 + i, 1); 
	}

	glm::ivec3 lastPlayerChunk(9999);
	int CHUNK_RADIUS = 4;

	instanceVBO.Bind();
	glBufferData(GL_ARRAY_BUFFER, instModels.size() * sizeof(glm::mat4), instModels.data(), GL_STATIC_DRAW);

	glm::vec3 lightPos = glm::vec3(0.0f);

	//glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    	while (!window.shouldClose())
    	{

		window.clear();
		window.setBGColor(glm::vec4(0.06f, 0.88f, 0.94f, 1.0f));
		window.deltaT();

		gui.createFrame();

		camera.lockInp(window.window);
		camera.Inputs(window.window, window.deltaTime);

		glCullFace(GL_BACK);
		glFrontFace(GL_CW);

		glm::ivec3 playerChunk = glm::ivec3(floor(camera.cameraPos.x / Chunk::SIZE_X), 0, floor(camera.cameraPos.z / Chunk::SIZE_Z));

		if (playerChunk != lastPlayerChunk) {
		    lastPlayerChunk = playerChunk;

		    for (int cx = -CHUNK_RADIUS; cx <= CHUNK_RADIUS; cx++) {
			for (int cz = -CHUNK_RADIUS; cz <= CHUNK_RADIUS; cz++) {
			    glm::ivec3 pos = playerChunk + glm::ivec3(cx, 0, cz);
			    if (loadedChunks.find(pos) == loadedChunks.end()) {
				loadedChunks.emplace(pos, Chunk(pos));
			    }
			}
		    }

		    std::vector<glm::ivec3> toRemove;
		    for (auto& [pos, chunk] : loadedChunks) {
			if (abs(pos.x - playerChunk.x) > CHUNK_RADIUS ||
			    abs(pos.z - playerChunk.z) > CHUNK_RADIUS)
			    toRemove.push_back(pos);
		    }
		    for (auto& pos : toRemove) loadedChunks.erase(pos);

		    instModels.clear();
		    for (auto& [pos, chunk] : loadedChunks) {
			for (auto& blockPos : chunk.blocks) {
			    glm::mat4 model = glm::translate(glm::mat4(1.0f), blockPos);
			    instModels.push_back(model);
			}
		    }
		    instanceVBO.Bind();
		    glBufferData(GL_ARRAY_BUFFER, instModels.size() * sizeof(glm::mat4), instModels.data(), GL_STATIC_DRAW);
		}

		defaultShader.Activate();
		cubeTexture.Bind();
		cubeVAO.Bind();
		
		lightPos = glm::vec3(camera.cameraPos.x + 10, 50, camera.cameraPos.z + 10);
		defaultShader.setVec3("lightPos", lightPos);
		defaultShader.setVec3("lightColor", glm::vec3(1.0f));
		defaultShader.setVec3("viewPos", camera.cameraPos);

		camera.Matrix(45.0f, 0.1f, 500.0f, defaultShader, SCR_WIDTH, SCR_HEIGHT);

		glDrawArraysInstanced(GL_TRIANGLES, 0, 36, instModels.size());

		ImGui::Begin("Settings");
		ImGui::Text("FPS: %.1f", 1.0f / window.deltaTime);
		ImGui::Text("Frame Time: %.2f ms", window.deltaTime * 1000.0f);
		ImGui::Text("Player X: %.1f", camera.cameraPos.x);
		ImGui::Text("Player Y: %.1f", camera.cameraPos.y);
		ImGui::Text("Player Z: %.1f", camera.cameraPos.z);
		ImGui::End();

		gui.renderFrame();

    	}

	gui.destroy();
    	glfwTerminate();
    	return 0;
}

void mouse_callback(GLFWwindow* window, double XposIn, double YposIn) {
    camera.mouse_callback(window, XposIn, YposIn, camera.isLocked);
}

