#include "graph_object.h"

const int DIST_BETW_NORMALS_PX = 100;


objects_and_vertices graph_object::generatePts(const graph* parentgraph, function fn, const GLfloat samplingfreq) {
	std::vector<graph_vertex> vtx_objs;
	std::vector<GLfloat> opengl_vtxs;

	GLfloat real_lb = fn.lb;
	GLfloat real_ub = fn.ub;

	if (fn.lb_inclusive) {
		real_lb += samplingfreq;
	}
	if (fn.ub_inclusive) {
		real_ub -= samplingfreq;
	}

	for (GLfloat x = real_lb; x <= real_ub; x += samplingfreq)
	{
		GLfloat y = fn.func->evaluate(x);
		auto vtx = graph_vertex(parentgraph, std::array<GLfloat, 3>{ x, y, 0.0f }, false);
		vtx_objs.push_back(vtx);
		//these are the real points so
		opengl_vtxs.insert(opengl_vtxs.end(), vtx.graph_pos.begin(), vtx.graph_pos.end());
	}
	return { vtx_objs, opengl_vtxs };
 }

//only the axes and normals are generated this way, so WILL be added to the draw list immediately and can hardcode primitive
graph_object::graph_object(graph* parent_graph, std::vector<graph_vertex> vertexobjects, std::array<GLfloat, 3> objcolour) : parentgraph(parent_graph), funcs(), drawing_primitive(GL_LINES), id(generateID()), checked(false), colour(objcolour)
{
	opengl_vertices.clear();
	vertex_objects = vertexobjects;

	for (const graph_vertex& vertex : vertex_objects)
	{
		opengl_vertices.insert(opengl_vertices.end(), vertex.graph_pos.begin(), vertex.graph_pos.end());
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
graph_object::graph_object(graph* parent_graph, const GLfloat samplingfreq, std::array<GLfloat, 3> objcolour, function linefuncs, bool addtodraw) : parentgraph(parent_graph), id(generateID()), funcs(linefuncs), checked(false), colour(objcolour)
{
	//default when not a bounded function is whole span of graph and inclusive inclusive
	auto objs_n_vtxs = generatePts(parentgraph, linefuncs, samplingfreq);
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

	parentgraph->addToArrs(*this, addtodraw);
}

graph_object graph_object::generateAxes(graph* parentgraph, std::array<GLfloat, 3> colour)
{
	std::vector<graph_vertex> axesVerts = {};
	//uses ndc as is simpler, always to end of viewport
	axesVerts.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ -1.0f, 0.0f, 0.0f }, true));
	axesVerts.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ 1.0f, 0.0f, 0.0f }, true));
	axesVerts.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ 0.0f, 1.0f, 0.0f }, true));
	axesVerts.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ 0.0f, -1.0f, 0.0f }, true));

	return graph_object(parentgraph, axesVerts, colour);
}

graph_object graph_object::generateNormals(graph* parentgraph, GLfloat axisNormalOffset, std::array<GLfloat, 3> colour)
{
	std::vector<graph_vertex> normals = {};
	//must be odd, middle point skipped
	const GLfloat xdivisions = parentgraph->windowx * 2 / DIST_BETW_NORMALS_PX;
	const GLfloat ydivisions = parentgraph->windowy * 2 / DIST_BETW_NORMALS_PX;
	//2.0f is cause it goes from -1 to 1 in NDC
	const GLfloat xstep = 2.0f * parentgraph->xspan / (xdivisions);
	const GLfloat ystep = 2.0f * parentgraph->yspan / (ydivisions);
	const GLfloat epsilon = 1e-6f;
	//add 1 as middle is skipped
	for (int i = 0; i < xdivisions + 1; i++)
	{
		float x = -parentgraph->xspan + i * xstep;

		// skip zero
		if (fabs(x) < 1e-6f)
			continue;

		if (x <= -parentgraph->xspan) x = -parentgraph->xspan + epsilon;

		// Vertical line (X-axis ticks)
		normals.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ x, -axisNormalOffset, 0.0f }, false));
		normals.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ x, axisNormalOffset, 0.0f }, false));
	}

	for (int i = 0; i < ydivisions + 1; i++)
	{
		float y = -parentgraph->yspan + i * ystep;

		// skip zero
		if (fabs(y) < 1e-6f)
			continue;

		if (y >= parentgraph->yspan) y = parentgraph->yspan - epsilon;

		// Horizontal line (Y-axis ticks)
		normals.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ -axisNormalOffset, y, 0.0f }, false));
		normals.push_back(graph_vertex(parentgraph, std::array<GLfloat, 3>{ axisNormalOffset, y, 0.0f }, false));
	}

	return graph_object(parentgraph, normals, colour);
}