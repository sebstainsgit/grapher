#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "graph.h"
#include <array>

class graph;

class graph_vertex {
public:
	std::array<GLfloat, 3> nominal_pos;
	std::array<GLfloat, 3> graph_pos;

	const graph* parentgraph;

	graph_vertex(const graph* parent_graph,  std::array<GLfloat, 3> nominal_pos, std::array<GLfloat, 3> graph_pos) : nominal_pos(nominal_pos), graph_pos(graph_pos), parentgraph(parent_graph) {};

	graph_vertex(const graph* parent_graph, std::array<GLfloat, 3> position, bool normalised);
	
	std::array<GLfloat, 3> scalecoords(std::array<GLfloat, 3> real_pos);
};