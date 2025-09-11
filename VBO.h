#ifndef VBO_CLASS_H
#define VBO_CLASS_H

#include<glad/glad.h>

class VBO
{
public:
	// Reference ID of the Vertex Buffer Object
	GLuint ID;
	
	VBO() {};
	VBO(const void* vertices, GLsizeiptr size);

	void Update(const void* data, GLsizeiptr size);

	void Bind() const;
	// Unbinds the VBO
	void Unbind() const;
	// Deletes the VBO
	void Delete() const;
};

#endif