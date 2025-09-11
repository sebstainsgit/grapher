#pragma once
#include "VAO.h"
#include "VBO.h"
#include "graph_vertex.h"
#include "func_parser.h"
#include "graph_object.h"
#include "shaderclass.h"
#include "AST.h"
#include "camera.h"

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

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

const enum Shaderfile { DEFAULT = 0 };

class graph_object;
class graph_vertex;

class graph {
private:
    std::vector<std::unique_ptr<graph_object>> graph_objects;
    std::vector<graph_object*> todrawobjects;

public:
    static graph* activeGraph;
    const int windowx;
    const int windowy;
    //total size of the graph
    const int xspan;
    const int yspan;

    bool drawz = false;
    bool held_left_click = false;
    //for zooming in, initally given xspan and yspan
    GLfloat xMin;
    GLfloat xMax;
    GLfloat yMin;
    GLfloat yMax;

    std::array<GLfloat, 3> backgroundColour;
    std::array<GLfloat, 3> axesColour;
    std::array<GLfloat, 3> gridColour;
    std::array<GLfloat, 3> normalsColour;

    Shader shader = Shader(DEFAULT);

    func_parser fnparser;

    camera cam;

    glm::mat4 proj;
    glm::mat4 view = glm::mat4(1.0f);

    graph(int span, int realwindowx, int realwindowy);
    graph(int xspan, int yspan, int realwindowx, int realwindowy);
    graph(int xspan, int yspan, int realwindowx, int realwindowy, std::array<GLfloat, 3> bg, std::array<GLfloat, 3> axes, std::array<GLfloat, 3> grid, std::array<GLfloat, 3> normals);
    
    void bindAndDraw();

    // to be in draw must be in graph_objects, so just check if both is wanted
    void addToArrs(graph_object obj, bool addtodraw);

    void addToDraw(graph_object& obj);

    void removeFromDraw(graph_object& obj);

    void generateGraph();

    void regenerateAll();

    void updatecheckboxes();
    
    void process_mouse(GLFWwindow* window, double xpos, double ypos);

    void process_key(GLFWwindow* window, int key, int scancode, int action, int mods);

    static void mouse_callback(GLFWwindow* window, double xpos, double ypos);

    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);

    void showlistimgui();

    void deleteall();
};