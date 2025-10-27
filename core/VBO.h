#ifndef VBO_H
#define VBO_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

class VBO
{
public:
	GLuint ID;

	VBO(GLfloat* verticies, GLsizeiptr size);

	void Bind();

	void Unbind();

	void Delete();
};

#endif 

