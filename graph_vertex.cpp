#include "graph_vertex.h"


graph_vertex::graph_vertex(const graph* parent_graph, std::array<GLfloat, 3> position, bool normalised) : parentgraph(parent_graph)
{
	if (normalised) 
	{
		this->graph_pos = position;
		this->nominal_pos = scalecoords(position);
	}
	else {
		this->graph_pos = scalecoords(position);
		this->nominal_pos = position;
	}
}

std::array<GLfloat, 3> graph_vertex::scalecoords(std::array<GLfloat, 3> coords)
{
	std::array<GLfloat, 3> normalized = {};
	normalized[0] = coords[0] / parentgraph->xspan;
	normalized[1] = coords[1] / parentgraph->yspan;
	normalized[2] = coords[2];
	return normalized;
}
