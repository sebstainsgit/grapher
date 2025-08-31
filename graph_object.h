#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <iostream>
#include <array>

#include "graph_vertex.h"
#include "graph.h"
#include "AST.h"
#include "VAO.h"
#include "VBO.h"

class graph;
class graph_vertex;
struct function;

struct objects_and_vertices {
	std::vector<graph_vertex> vtx_objs;
	std::vector<GLfloat> opengl_vtxs;
};

class graph_object
{
private:
	static int generateID() {
		static int nextId = 0;
		return nextId++;
	}
public:
	const int id;
	std::vector<graph_vertex> vertex_objects;
	std::vector<GLfloat> opengl_vertices;

	VAO object_VAO;
	VBO object_VBO;

	std::array<GLfloat, 3> colour;

	GLenum drawing_primitive;

	function funcs;

	graph* parentgraph;

	bool checked = false;  // checkbox state

	bool isChecked() const { return checked; }
	void setChecked(bool state) { checked = state; }
	//whether to draw or not
	objects_and_vertices generatePts(const graph* parentgraph, function fn, GLfloat samplingfreq);
	bool operator==(const graph_object other) { return id == other.id;  };

	static graph_object generateAxes(graph* parentgraph, std::array<GLfloat, 3> colour);
	static graph_object generateNormals(graph* parentgraph, GLfloat axisNormalOffset, std::array<GLfloat, 3> colour);
	//now done on generation inside function
	//static graph_object generatePoints(const graph* parentgraph, std::array<GLfloat, 3> colour);

	graph_object() : id(generateID()), parentgraph(nullptr), drawing_primitive(GL_LINE_STRIP) {};
	//this constructor used for user generated lines
	graph_object(graph* parent_graph, const GLfloat samplingfreq, std::array<GLfloat, 3> colour, function linefuncs, bool addtodraw);
	//this constructor used for axes and normals
	graph_object(graph* parentgraph, std::vector<graph_vertex> vertex_objects, std::array<GLfloat, 3> colour);
};

