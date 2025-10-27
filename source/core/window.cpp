#include "../../core/window.h"

Window::Window(const char* title, int width, int height){
	
	glfwInit();

    	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
    	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_SAMPLES, 6);

	window = glfwCreateWindow(width, height, title, NULL, NULL);

	glfwMakeContextCurrent(window);

	gladLoadGL();
  	glViewport(0, 0, width, height);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	glEnable(GL_STENCIL_TEST);
	glEnable(GL_BLEND);
	glEnable(GL_CULL_FACE);

}

Window::~Window(){

  glfwDestroyWindow(window);
  glfwTerminate();

}

void Window::clear() {
	glfwPollEvents();
        glfwSwapBuffers(window);
  	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}
