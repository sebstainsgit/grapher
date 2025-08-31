#pragma once
#include "VAO.h"
#include "VBO.h"
#include "graph_vertex.h"
#include "func_parser.h"
#include "graph_object.h"
#include "shaderclass.h"
#include "AST.h"

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <string>
#include <vector>
#include <array>
#include <memory>
#include <algorithm>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class graph_object;
class graph_vertex;

class graph {
private:
    std::vector<std::unique_ptr<graph_object>> graph_objects;
    std::vector<graph_object*> todrawobjects;

public:
    const int windowx;
    const int windowy;

    const int xspan;
    const int yspan;

    std::array<GLfloat, 3> backgroundColour;
    std::array<GLfloat, 3> axesColour;
    std::array<GLfloat, 3> gridColour;
    std::array<GLfloat, 3> normalsColour;

    Shader shaderprogram;

    func_parser fnparser;

    graph(int span, int realwindowx, int realwindowy);
    graph(int xspan, int yspan, int realwindowx, int realwindowy);
    graph(int xspan, int yspan, int realwindowx, int realwindowy, std::array<GLfloat, 3> bg, std::array<GLfloat, 3> axes, std::array<GLfloat, 3> grid, std::array<GLfloat, 3> normals);
    
    void bindAndDraw();

    // to be in draw must be in graph_objects, so just check if both is wanted
    void addToArrs(graph_object obj, bool addtodraw);

    void addToDraw(graph_object& obj);

    void removeFromDraw(graph_object& obj);

    void generateGraph();

    void updatecheckboxes();
    void showlistimgui();

    void deleteall();
};