#ifndef VAO_CLASS_H
#define VAO_CLASS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "VBO.h"

class VAO
{
public:
	// ID reference for the Vertex Array Object
	GLuint ID;

	VAO();

	// Links a VBO to the VAO using a certain layout
	void LinkAttrib(VBO& VBO, GLuint layout, GLuint numcomponents, GLenum type, GLsizeiptr stride, void* offset);
	
	void Bind() const;
	
	void Unbind() const;
	
	void Delete() const;
};
#endif