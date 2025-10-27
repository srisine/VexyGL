#ifndef WINDOW_H
#define WINDOW_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Window{

	public:
		GLFWwindow* window;
		float currTime = 0.0f;
		float deltaTime = 0.0f;
		float lstTime = 0.0f;

		Window(const char* title = "Enigma Engine", int width = 1080, int height = 720);
		~Window();

		void clear();
		void setBGColor(glm::vec4 value = glm::vec4(0.2f, 0.3f, 0.3f, 1.0f)) {glClearColor(value.x, value.y, value.y, 1.f);}
		bool shouldClose() { return glfwWindowShouldClose(window); }
		void deltaT(){
			currTime = static_cast<float>(glfwGetTime());
			deltaTime = currTime - lstTime;
			lstTime = currTime;
		}

};

#endif
