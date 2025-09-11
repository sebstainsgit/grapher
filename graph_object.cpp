#include "graph_object.h"
const GLfloat DIST_BETW_NORMALS_PX = 50;

std::vector<graph_vertex> graph_object::getnormalVerts(GLfloat offset) {
	std::vector<graph_vertex> newVerts = {};
	// Generate normals
	float dx_per_pixel = (parentgraph->xMax - parentgraph->xMin) / parentgraph->windowx;
	float dy_per_pixel = (parentgraph->yMax - parentgraph->yMin) / parentgraph->windowy;
	float xstep = dx_per_pixel * DIST_BETW_NORMALS_PX;
	float ystep = dy_per_pixel * DIST_BETW_NORMALS_PX;
	float epsilon = 1e-6f;
	for (float x = parentgraph->xMin; x <= parentgraph->xMax; x += xstep) {
		if (fabs(x) < epsilon) continue;
		newVerts.push_back({ parentgraph, {x, -offset, 0.0f} });
		newVerts.push_back({ parentgraph, {x, offset, 0.0f} });
		if (parentgraph->drawz) {
			newVerts.push_back(graph_vertex(parentgraph, { x, 0.0f, -offset }));
			newVerts.push_back(graph_vertex(parentgraph, { x, 0.0f, offset }));
		}
	}
	for (float y = parentgraph->yMin; y <= parentgraph->yMax; y += ystep) {
		if (fabs(y) < epsilon) continue;
		newVerts.push_back({ parentgraph, {-offset, y, 0.0f} });
		newVerts.push_back({ parentgraph, {offset, y, 0.0f} });
		if (parentgraph->drawz) {
			newVerts.push_back(graph_vertex(parentgraph, { 0.0f, y, -offset }));
			newVerts.push_back(graph_vertex(parentgraph, { 0.0f, y, offset }));
		}
	}
	if (parentgraph->drawz) {
		// Horizontal normals (parallel to x axis)
		for (float z = parentgraph->yMin; z <= parentgraph->yMax; z += xstep) {
			if (fabs(z) < epsilon) continue; // skip x-axis
			newVerts.push_back(graph_vertex(parentgraph, { 0.0f, -offset, z }));
			newVerts.push_back(graph_vertex(parentgraph, { 0.0f, offset, z }));

			newVerts.push_back(graph_vertex(parentgraph, { -offset, 0.0f, z }));
			newVerts.push_back(graph_vertex(parentgraph, { offset, 0.0f, z }));
		}
	}

	return newVerts;
}
//has to be done this way becuase is directly manipulating newVerts
void graph_object::regenerate(bool isAxis, bool isGrid, GLfloat offset) {
	std::vector<graph_vertex> newVerts;

	newVerts.clear();
	opengl_vertices.clear();

	if (isAxis) {
		// Generate axes vertices
		newVerts.push_back({ parentgraph, {parentgraph->xMin, 0.0f, 0.0f} });
		newVerts.push_back({ parentgraph, {parentgraph->xMax, 0.0f, 0.0f} });
		newVerts.push_back({ parentgraph, {0.0f, parentgraph->yMin, 0.0f} });
		newVerts.push_back({ parentgraph, {0.0f, parentgraph->yMax, 0.0f} });
		if (parentgraph->drawz) {
			newVerts.push_back({ parentgraph, {0.0f, 0.0f, -(GLfloat)parentgraph->xspan} });
			newVerts.push_back({ parentgraph, {0.0f, 0.0f, (GLfloat)parentgraph->xspan} });
		}
	}
	else if (isGrid) {
		if (!parentgraph->held_left_click) {
			newVerts = getnormalVerts(offset);
		}
	}
	else {
		newVerts = getnormalVerts(offset);
	}

	// Copy vertices into opengl_vertices
	opengl_vertices.reserve(newVerts.size() * 3);
	for (const auto& v : newVerts)
		opengl_vertices.insert(opengl_vertices.end(), v.opengl_point.begin(), v.opengl_point.end());

	vertex_objects = std::move(newVerts);

	// Update the existing VBO — do NOT recreate VAO/VBO
	object_VBO.Update(opengl_vertices.data(), opengl_vertices.size() * sizeof(GLfloat));
}


objects_and_vertices graph_object::generatePts(const graph* parentgraph, function fn) {
	std::vector<graph_vertex> vtx_objs;
	std::vector<GLfloat> opengl_vtxs;

	float dx_per_pixel = (parentgraph->xMax - parentgraph->xMin) / parentgraph->windowx;

	GLfloat real_lb = fn.lb;
	GLfloat real_ub = fn.ub;

	if (fn.lb_inclusive) real_lb += dx_per_pixel;
	if (fn.ub_inclusive) real_ub -= dx_per_pixel;

	for (GLfloat unmapped_num = real_lb; unmapped_num <= real_ub; unmapped_num += dx_per_pixel) {
		GLfloat mapped_num = fn.func->evaluate(unmapped_num);
		auto vtx = graph_vertex(parentgraph, fn.input_variable, fn.output_variable, { unmapped_num, mapped_num });
		vtx_objs.push_back(vtx);
		opengl_vtxs.insert(opengl_vtxs.end(), vtx.opengl_point.begin(), vtx.opengl_point.end());
		/*if (y > parentgraph->yspan && !isEndOfSegment) {
			//add and if not end of segment make a new "lin" so line strip doenst bug out

			//burn through all higher
			while (fn.func->evaluate(x) > parentgraph->xspan) {
				x += dx_per_pixel;
			}
			x += dx_per_pixel;

		}
		auto vtx = graph_vertex(parentgraph, { x, y, 0.0f });
		vtx_objs.push_back(vtx);
		opengl_vtxs.insert(opengl_vtxs.end(), vtx.nominal_pos.begin(), vtx.nominal_pos.end());
		*/
	}

	return { vtx_objs, opengl_vtxs };
}


//only the axes and normals are generated this way, so WILL be added to the draw list immediately and can hardcode primitive. yes affected by regen cause of zs
graph_object::graph_object(graph* parent_graph, std::vector<graph_vertex> vertexobjects, std::array<GLfloat, 3> objcolour) : parentgraph(parent_graph), funcs(), drawing_primitive(GL_LINES), id(generateID()), checked(false), colour(objcolour), affected_by_regen(true)
{
	opengl_vertices.clear();
	vertex_objects = vertexobjects;

	for (const graph_vertex& vertex : vertex_objects)
	{
		opengl_vertices.insert(opengl_vertices.end(), vertex.nominal_pos.begin(), vertex.nominal_pos.end());
	}

	object_VBO = VBO(opengl_vertices.data(), static_cast<GLsizeiptr>(opengl_vertices.size() * sizeof(GLfloat)));
	object_VAO = VAO();

	object_VAO.Bind();
	object_VBO.Bind();
	// Links graph_coords to VAO
	object_VAO.LinkAttrib(object_VBO, 0, 3, GL_FLOAT, 3 * sizeof(GLfloat), (void*)0);
	object_VBO.Unbind();
	object_VAO.Unbind();

	//normals and axes must be drawn so add to draw
	parentgraph->addToArrs(*this, true);
}
//this constructor is used when graph's points have not been generated yet, so not immediately drawn. not a bounded function so put defaults
graph_object::graph_object(graph* parent_graph, std::array<GLfloat, 3> objcolour, function linefuncs, bool addtodraw) : parentgraph(parent_graph), id(generateID()), funcs(linefuncs), checked(false), colour(objcolour), affected_by_regen(false)
{
	//default when not a bounded function is whole span of graph and inclusive inclusive
	auto objs_n_vtxs = generatePts(parentgraph, linefuncs);
	vertex_objects = objs_n_vtxs.vtx_objs;
	opengl_vertices = objs_n_vtxs.opengl_vtxs;

	object_VBO = VBO(opengl_vertices.data(), static_cast<GLsizeiptr>(opengl_vertices.size() * sizeof(GLfloat)));
	object_VAO = VAO();

	object_VAO.Bind();
	object_VBO.Bind();
	// Links graph_coords to VAO
	object_VAO.LinkAttrib(object_VBO, 0, 3, GL_FLOAT, 3 * sizeof(GLfloat), (void*)0);
	object_VBO.Unbind();
	object_VAO.Unbind();
	//must be a user generated line
	drawing_primitive = GL_LINE_STRIP;

	//adds to both memory and todraw
	parentgraph->addToArrs(*this, addtodraw);
}

graph_object graph_object::generateAxes(graph* parentgraph, std::array<GLfloat, 3> colour)
{
	std::vector<graph_vertex> axesVerts = {};
	axesVerts.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ parentgraph->xMin, 0.0f, 0.0f }));
	axesVerts.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ parentgraph->xMax, 0.0f, 0.0f }));
	axesVerts.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ 0.0f, parentgraph->yMin, 0.0f }));
	axesVerts.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ 0.0f, parentgraph->yMax, 0.0f }));

	return graph_object(parentgraph, axesVerts, colour);
}
//unfortunately have to copy the exact smae function because here its nonasttic
graph_object graph_object::generateNormals(graph* parentgraph, GLfloat axisNormalOffset, std::array<GLfloat, 3> colour)
{
	std::vector<graph_vertex> newVerts = {};

	float dx_per_pixel = (parentgraph->xMax - parentgraph->xMin) / parentgraph->windowx;
	float dy_per_pixel = (parentgraph->yMax - parentgraph->yMin) / parentgraph->windowy;
	float xstep = dx_per_pixel * DIST_BETW_NORMALS_PX;
	float ystep = dy_per_pixel * DIST_BETW_NORMALS_PX;
	float epsilon = 1e-6f;
	for (float x = parentgraph->xMin; x <= parentgraph->xMax; x += xstep) {
		if (fabs(x) < epsilon) continue;
		newVerts.push_back({ parentgraph, {x, -axisNormalOffset, 0.0f} });
		newVerts.push_back({ parentgraph, {x, axisNormalOffset, 0.0f} });
		if (parentgraph->drawz) {
			newVerts.push_back(graph_vertex(parentgraph, { x, 0.0f, -axisNormalOffset }));
			newVerts.push_back(graph_vertex(parentgraph, { x, 0.0f, axisNormalOffset }));
		}
	}
	for (float y = parentgraph->yMin; y <= parentgraph->yMax; y += ystep) {
		if (fabs(y) < epsilon) continue;
		newVerts.push_back({ parentgraph, {-axisNormalOffset, y, 0.0f} });
		newVerts.push_back({ parentgraph, {axisNormalOffset, y, 0.0f} });
		if (parentgraph->drawz) {
			newVerts.push_back(graph_vertex(parentgraph, { 0.0f, y, -axisNormalOffset }));
			newVerts.push_back(graph_vertex(parentgraph, { 0.0f, y, axisNormalOffset }));
		}
	}
	if (parentgraph->drawz) {
		// Horizontal normals (parallel to x axis)
		for (float z = parentgraph->yMin; z <= parentgraph->yMax; z += xstep) {
			if (fabs(z) < epsilon) continue; // skip x-axis
			newVerts.push_back(graph_vertex(parentgraph, { 0.0f, -axisNormalOffset, z }));
			newVerts.push_back(graph_vertex(parentgraph, { 0.0f, axisNormalOffset, z }));

			newVerts.push_back(graph_vertex(parentgraph, { -axisNormalOffset, 0.0f, z }));
			newVerts.push_back(graph_vertex(parentgraph, { axisNormalOffset, 0.0f, z }));
		}
	}

	return graph_object(parentgraph, newVerts, colour);
}


