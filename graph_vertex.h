#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "graph.h"
#include <vector>
#include <array>
#include <string>
#include <iostream>

class graph;

class graph_vertex {
public:
	std::array<GLfloat, 3> nominal_pos;
	std::vector<GLfloat> opengl_point;

	const graph* parentgraph;

	std::string input_v;
	std::string output_v;

	graph_vertex(const graph* parent_graph, std::string input_v, std::string output_v, std::array<GLfloat, 2> nom_2_dimensions);
	graph_vertex(const graph* parent_graph, std::array<GLfloat, 3> nominal) : parentgraph(parent_graph), nominal_pos(nominal), opengl_point({ nominal[0], nominal[1], nominal[2] }) {};

};