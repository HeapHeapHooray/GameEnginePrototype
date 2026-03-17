#include <gl\glew.h>
#include <GLFW\glfw3.h>
#include "Window.h"
#include <iostream>
using namespace std;
void windowResize(GLFWwindow *_window, int width, int height);
#pragma region Constructors
Window::Window(int width,int height,const char *title)
{
	w_Width = width;
	w_Height = height;
	w_Title = title;
	initialize_();
}
Window::Window(int width, int height)
{
	w_Width = width;
	w_Height = height;
	initialize_();
}
Window::~Window()
{
	glfwTerminate();
}
#pragma endregion
void Window::initialize_()
{//TODO: Optimize!
if (!glfwInit())
{
	glfwTerminate();
	cout << "GLFW Fails!\nGLEW Fails!" << endl;
	return;
}
	window_ = glfwCreateWindow(w_Width, w_Height, w_Title, NULL, NULL);
	if (!window_)
	{
		glfwTerminate();
		cout << "GLFW Fails!\nGLEW Fails!" << endl;
		return;
	}
		glfwMakeContextCurrent(window_);
		glfwSetWindowSizeCallback(window_, windowResize);
		cout << "GLFW Initialized!" << endl;
		if (glewInit() != GLEW_OK)
		{
			cout << "GLEW Fails!" << endl; 
			return;
		}
		else
			cout << "GLEW Initialized!" << endl;
			cout << glGetString(GL_VERSION) << endl;
			cout << glGetString(GL_SHADING_LANGUAGE_VERSION) << endl;
	
}
void Window::clear()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glClearColor(0, 0.7, 1, 1);
}
void Window::update()
{
	glfwPollEvents();
	glfwSwapBuffers(window_);
}
void windowResize(GLFWwindow *_window,int width,int height){ glViewport(0, 0, width, height);}
bool Window::isClosed(){ return glfwWindowShouldClose(window_) ? true:false; }
void Window::EnableVSync(bool enable){ glfwSwapInterval(enable); }



