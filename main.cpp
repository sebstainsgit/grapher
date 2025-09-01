#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "shaderclass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "graph_vertex.h"
#include "graph_object.h"
#include "graph.h"

#include <iostream>
#include <vector>
#include <array>
#include <unordered_map>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#define ASSERT(x) if(!(x)) __debugbreak();
#define GlCall(x) GlClearError();\
	x;\
	ASSERT(GlLogCall(#x, __FILE__, __LINE__));

const float epsilon = 0.001f;
const float axisnormaloffset = 0.02f;
const float titlebarheight = 32;
const GLuint width = 900;
const GLuint height = 900;
const GLfloat samplingfrequency = 0.01f;

const std::array<GLfloat, 3> BLACK = { 0.0f, 0.0f, 0.0f };
const std::array<GLfloat, 3> WHITE = { 1.0f, 1.0f, 1.0f };
const std::array<GLfloat, 3> LIGHT_GREY = { 0.83f, 0.83f, 0.83f };
const std::array<GLfloat, 3> RED = { 1.0f, 0.0f, 0.0f };
const std::array<GLfloat, 3> GREEN = { 0.0f, 1.0f, 0.0f };
const std::array<GLfloat, 3> BLUE = { 0.0f, 0.0f, 1.0f };


static void GlClearError() 
{
	while (glGetError() != GL_NO_ERROR);
}

static bool GlLogCall(const char* function, const char* file, int line)
{
	while (GLenum error = glGetError())
	{
		std::cout << "[OpenGL error]" << "(" << error << ") " << function << " " << file << ": " << line << std::endl;
		return false;
	}
}

std::array<GLfloat, 3> randomColour() {
	return { static_cast<GLfloat>(rand()) / static_cast <float> (RAND_MAX), static_cast<GLfloat>(rand()) / static_cast <float> (RAND_MAX), static_cast<GLfloat>(rand()) / static_cast <float> (RAND_MAX) };
}

int main()
{
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GL_SAMPLES, 8);

	GLFWwindow* window = glfwCreateWindow(width, height, "Fuh", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	gladLoadGL();

	glEnable(GL_MULTISAMPLE);

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;

	ImGui::StyleColorsDark();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");
	graph maingraph = graph(10, 10, width, height, WHITE, BLACK, LIGHT_GREY, RED);
	auto f = func_parser(&maingraph);
	auto fn = f.getfunc("x^2");
	std::cout << fn.string_func;
	maingraph.generateGraph();
	//points are generated on creation of graph_object
	graph_object lineVerts(&maingraph, samplingfrequency, BLUE, maingraph.fnparser.getfunc("x"), true);

	glLineWidth(2.0f);

	glfwSwapInterval(1);

	maingraph.shaderprogram.Activate();

	char buffer[128] = "";

	while (!glfwWindowShouldClose(window))
	{
		glClearColor(maingraph.backgroundColour[0], maingraph.backgroundColour[1], maingraph.backgroundColour[2], 1.0f);

		glClear(GL_COLOR_BUFFER_BIT);

		maingraph.bindAndDraw();

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		ImGui::Begin("I'm tuff");
		ImGui::Text("You're also tuff twin");
		maingraph.showlistimgui();
 
		ImGui::InputText("= y", buffer, IM_ARRAYSIZE(buffer));

		if (ImGui::Button("Evaluate")) {
			std::string expr(buffer);
			function parsedfunc = maingraph.fnparser.getfunc(expr);
			graph_object lineVerts(&maingraph, samplingfrequency, randomColour(), maingraph.fnparser.getfunc(expr), true);

			//clear buffer
			buffer[0] = '\0';
		}
		ImGui::End();

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		
		glfwSwapBuffers(window);

		glfwPollEvents();
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	// Delete all the objects we've created
	maingraph.deleteall();

	glfwDestroyWindow(window);

	glfwTerminate();
	return 0;
}