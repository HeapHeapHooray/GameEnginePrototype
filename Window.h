#pragma once
#include <GLFW\glfw3.h>
class Window
{
private:
	GLFWwindow *window_;
	int w_Width,w_Height=NULL;
	const char *w_Title="New Window";
	void initialize_();
	
public:  //TODO: Reset Function.
	Window(int width,int height,const char *title);
	Window(int width, int height);
	~Window();
	void clear();
	void update();
	void render();
	void EnableVSync(bool enable);
	bool isClosed();
};

