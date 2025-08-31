#ifndef VBO_CLASS_H
#define VBO_CLASS_H

#include<glad/glad.h>

class VBO
{
public:
	// Reference ID of the Vertex Buffer Object
	GLuint ID;
	
	VBO() = default;
	VBO(const void* vertices, GLsizeiptr size);

	// Binds the VBO
	void Bind() const;
	// Unbinds the VBO
	void Unbind() const;
	// Deletes the VBO
	void Delete() const;
};

#endif