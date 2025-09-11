#include "graph_vertex.h"
#include "graph.h"
//makes input and output variables correct; "fills in" spare nominal 
std::array<GLfloat, 3> to_dimension_nominal(std::string input_v, std::string output_v, std::array<GLfloat, 2> nominal) {
	//nominal[0] = input, nominal[1] = output
	auto x = 0.0f;
	auto y = 0.0f;
	auto z = 0.0f;
	if (input_v == "x") {
		x = nominal[0];
		if (output_v == "y") {
			y = nominal[1];
		}
		else {
			z = nominal[0];
		}
	} else if (input_v == "y") {
		y = nominal[0];
		if (output_v == "z") {
			z = nominal[1];
		}
		else {
			x = nominal[1];
		}
	} else if (input_v == "z") {
		z = nominal[0];
		if (output_v == "x") {
			x = nominal[1];
		}
		else {
			y = nominal[1];
		}
	}
	return { x, y, z };
}

std::vector<GLfloat> nominal_to_opengl(std::array<GLfloat, 3> nominal) {
	//add offset later
	return std::vector<GLfloat>{nominal[0], nominal[1], nominal[2]};
}
//for things with different possible dimensions, not for axes n shi
graph_vertex::graph_vertex(const graph* parent_graph, std::string in_v, std::string out_v, std::array<GLfloat, 2> nom_2_dimensions) : input_v(in_v), output_v(out_v), parentgraph(parent_graph) {
	auto nom_3_dimension = to_dimension_nominal(in_v, out_v, nom_2_dimensions);
	nominal_pos = nom_3_dimension;
	opengl_point = nominal_to_opengl(nom_3_dimension);
}