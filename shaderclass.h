#pragma once
#ifndef SHADER_CLASS_H
#define SHADER_CLASS_H

#include<glad/glad.h>
#include<fstream>
#include<sstream>
#include<iostream>
#include<cerrno>
#include<array>
#include<glm/gtc/type_ptr.hpp>

#include<string>

std::string get_file_contents(const char* filename);

class Shader
{
	public:
		GLuint ID;
		GLint uColourLocation;

		Shader(const int filepair);

		void Activate();
		void setColour(const std::array<GLfloat, 3>& colour);
		void Delete();
		void setMat4(const std::string& name, const glm::mat4& mat);

};
#endif
