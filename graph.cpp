#include "graph.h"

graph* graph::activeGraph = nullptr;

graph::graph(int span, int realwindowx, int realwindowy)
    : xspan(span),
    yspan(span),
    windowx(realwindowx),
    windowy(realwindowy),
    backgroundColour({ 1.0f, 1.0f, 1.0f }),
    axesColour({ 0.0f, 0.0f, 0.0f }),
    gridColour({ 0.83f, 0.83f, 0.83f }),
    normalsColour({ 1.0f, 0.0f, 0.0f }),
    graph_objects(),
    todrawobjects(),
    fnparser(this),
    xMin(-span),
    xMax(span),
    yMin(-span),
    yMax(span),
    cam(0.0f, 0.0f, xspan),
    proj(glm::ortho(xMin, xMax, yMin, yMax, -100.0f, 100.0f))
{
}

graph::graph(int xspan, int yspan, int realwindowx, int realwindowy)
    : xspan(xspan),
    yspan(yspan),
    windowx(realwindowx),
    windowy(realwindowy),
    backgroundColour({ 1.0f, 1.0f, 1.0f }),
    axesColour({0.0f, 0.0f, 0.0f}),
    gridColour({0.83f, 0.83f, 0.83f}),
    normalsColour({1.0f, 0.0f, 0.0f}),
    graph_objects(),
    todrawobjects(),
    fnparser(this),
    xMin(-xspan),
    xMax(xspan),
    yMin(-yspan),
    yMax(yspan),
    cam(0.0f, 0.0f, xspan),
    proj(glm::ortho(xMin, xMax, yMin, yMax, -100.0f, 100.0f))
{
}

graph::graph(int xspan, int yspan, int realwindowx, int realwindowy, std::array<GLfloat, 3> bg, std::array<GLfloat, 3> axes, std::array<GLfloat, 3> grid, std::array<GLfloat, 3> normals)
    : xspan(xspan),
    yspan(yspan),
    windowx(realwindowx),
    windowy(realwindowy),
    backgroundColour(bg),
    axesColour(axes),
    gridColour(grid),
    normalsColour(normals),
    graph_objects(),
    todrawobjects(),
    fnparser(this),
    xMin(-xspan),
    xMax(xspan),
    yMin(-yspan),
    yMax(yspan),
    cam(0.0f, 0.0f, xspan),
    proj(glm::ortho(xMin, xMax, yMin, yMax, -100.0f, 100.0f))
{
}

void graph::addToArrs(graph_object obj, bool drawNow) {
    auto ptr = std::make_unique<graph_object>(std::move(obj));

    if (drawNow) {
        todrawobjects.push_back(ptr.get());
    }

    graph_objects.push_back(std::move(ptr));
}


void graph::addToDraw(graph_object& obj) {
    todrawobjects.push_back(&obj);
}

void graph::removeFromDraw(graph_object& obj) {
    todrawobjects.erase(std::remove(todrawobjects.begin(), todrawobjects.end(), &obj), todrawobjects.end());
}

// Draw all objects in todrawobjects
void graph::bindAndDraw() {
    shader.Activate();

    for (auto objPtr : todrawobjects) {
        objPtr->object_VAO.Bind();
        //passes the color to the shader
        shader.setColour(objPtr->colour);

       shader.setMat4("projection", proj * view);

        glDrawArrays(objPtr->drawing_primitive, 0, objPtr->opengl_vertices.size() / 3);

        objPtr->object_VAO.Unbind();
    }
}


// Delete VAO and VBO of all objects
void graph::deleteall() {
    for (auto& objPtr : graph_objects) {
        objPtr->object_VAO.Delete();
        objPtr->object_VBO.Delete();
    }
    shader.Delete();
}

void graph::updatecheckboxes() {
    for (auto& obj : graph_objects) {
        graph_object* raw = obj.get();
        bool inToDraw = std::find(todrawobjects.begin(), todrawobjects.end(), raw) != todrawobjects.end();
        obj->setChecked(inToDraw);
    }
}

void graph::generateGraph() {
    //assignment is uneccesary as items are already added to the array so actual object does not need to change
    graph_object::generateNormals(this, (GLfloat)xspan, gridColour);

    graph_object::generateNormals(this, (GLfloat)xspan / 50, normalsColour);

    graph_object::generateAxes(this, axesColour);

}

void graph::regenerateAll() {
    //goes grid, axes, normals then points as axes should be drawn over as should always be visible
    graph_objects[0]->regenerate(false, true, (GLfloat)xspan);
    //normals
    graph_objects[1]->regenerate(false, false, (GLfloat)xspan / 50);
    //axes
    graph_objects[2]->regenerate(true, false, 0.0f);

    // rebuild todrawobjects
    todrawobjects.clear();
    for (auto& obj : graph_objects) {
        if (obj->isChecked())
            todrawobjects.push_back(obj.get());
    }
}


void graph::mouse_callback(GLFWwindow* window, double xpos, double ypos) {

    ImGui_ImplGlfw_CursorPosCallback(window, xpos, ypos);

    if (graph::activeGraph) {
        graph::activeGraph->process_mouse(window, xpos, ypos);
    }

}

void graph::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    ImGuiIO& io = ImGui::GetIO();

    //lets imgui handle it first
    ImGui_ImplGlfw_KeyCallback(window, key, scancode, action, mods);

    if (!io.WantCaptureKeyboard && graph::activeGraph && (key == GLFW_KEY_X || key == GLFW_KEY_Y || key == GLFW_KEY_Z)) {
        graph::activeGraph->process_key(window, key, scancode, action, mods);
    }
}


void graph::process_key(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_X && action == GLFW_PRESS) {
        view = cam.getViewFromDirection(0);
    } else if (key == GLFW_KEY_Y && action == GLFW_PRESS) {
        view = cam.getViewFromDirection(1);
    } else if (key == GLFW_KEY_Z && action == GLFW_PRESS) {
        view = cam.getViewFromDirection(2);
    }
    if (drawz) {
        drawz = false;
        regenerateAll();
    }
};

//hacky
void graph::process_mouse(GLFWwindow* window, double xpos, double ypos) {
    ImGuiIO& io = ImGui::GetIO();

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS && !io.WantCaptureMouse) {
        if (!held_left_click) held_left_click =  true;

        if (!drawz) {
            drawz = true;
            regenerateAll();
        }

        static double lastX = xpos;
        static double lastY = ypos;

        double dx = xpos - lastX;
        double dy = ypos - lastY;

        lastX = xpos;
        lastY = ypos;

        cam.processMouseDrag(dx, dy);
        view = cam.getViewMatrix();
    }
    else {
        if (held_left_click) {
            held_left_click = false;
            regenerateAll();
        }
    }
}

void graph::showlistimgui()
{
    updatecheckboxes();
    ImVec2 child_size = ImVec2(0, 200);

    ImGui::BeginChild("ScrollableList", child_size, true);

    for (int i = 0; i < graph_objects.size(); i++)
    {
        auto& obj = graph_objects[i];
        if (obj->funcs.func == nullptr) continue;

        // label
        ImGui::Text("%s", obj->funcs.string_func.c_str());
        ImGui::SameLine(ImGui::GetWindowWidth() - 150);

        // checkbox bound to the object itself
        bool checked = obj->isChecked();
        if (ImGui::Checkbox(("##chk" + std::to_string(i)).c_str(), &checked)) {
            obj->setChecked(checked);

            if (checked) {
                // add to todrawobjects if not already
                if (std::find(todrawobjects.begin(), todrawobjects.end(), obj.get()) == todrawobjects.end())
                    todrawobjects.push_back(obj.get());
            }
            else// remove from todrawobjects
 {
                todrawobjects.erase(std::remove(todrawobjects.begin(), todrawobjects.end(), obj.get()), todrawobjects.end());
            }
        }

        ImGui::SameLine();
        ImGui::ColorEdit3(("##colour" + std::to_string(i)).c_str(),
            obj->colour.data(),
            ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel);
    }

    ImGui::EndChild();
}
