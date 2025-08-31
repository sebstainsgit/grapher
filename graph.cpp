#include "graph.h"

const enum Shaderfile { DEFAULT = 0 };

graph::graph(int span, int realwindowx, int realwindowy)
    : xspan(span),
    yspan(span),
    windowx(realwindowx),
    windowy(realwindowy),
    backgroundColour({ 1.0f, 1.0f, 1.0f }),
    axesColour({ 0.0f, 0.0f, 0.0f }),
    gridColour({ 0.83f, 0.83f, 0.83f }),
    normalsColour({ 1.0f, 0.0f, 0.0f }),
    shaderprogram(Shader(DEFAULT)),
    graph_objects(),
    todrawobjects(),
    fnparser(this)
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
    shaderprogram(Shader(DEFAULT)),
    graph_objects(),
    todrawobjects(),
    fnparser(this)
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
    shaderprogram(Shader(DEFAULT)),
    graph_objects(),
    todrawobjects(),
    fnparser(this)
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
    shaderprogram.Activate();

    for (auto objPtr : todrawobjects) {
        objPtr->object_VAO.Bind();
        //passes the color to the shader
        shaderprogram.setColour(objPtr->colour);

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
    shaderprogram.Delete();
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
    graph_object::generateAxes(this, axesColour);
    graph_object::generateNormals(this, xspan, gridColour);
    graph_object::generateNormals(this, (GLfloat)xspan / 50, normalsColour);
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
            else                // remove from todrawobjects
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
