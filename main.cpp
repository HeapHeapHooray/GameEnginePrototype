#include <gl\glew.h>
#include <GLFW\glfw3.h>
#include <iostream>
#include "Window.h"
#include <maths.h>
#include "graphics\Shader.h"
#include "graphics\VertexBuffer.h"
#include "graphics\IndexBuffer.h"
#include "graphics\VertexArray.h"
#include "graphics\VertexArrayExplicit.h"
#include "graphics\Mesh.h"
#include "Bitmap.h"
using namespace std;
using namespace GameEnginePrototype::maths;
using namespace GameEnginePrototype::graphics;
int main()
{
	Window GameWindow(800, 600, "Teste");
	GameWindow.EnableVSync(false);
	{
		
		std::cout << glfwGetVersionString() << endl;
		std::cout << vec2::distance(vec2(2.716156, 2), vec2(1.19, 1.0001)) << endl;
 		double s = sin(10 * (3.141592653589793 / 180));
		std::cout << s << endl;
		Quaternion quat(0, 0, 1, 1);
		vec4 notnorm(5, 3, 2, 1);
		std::cout << vec2(2, 5) * 30 << std::endl;
		std::cout << vec3(3, 1, 2) * 2 << endl;
		std::cout << Quaternion().fromAxis(vec3(0, 0, 1), 1).Rotate(vec3(1, 1, 0)) << endl;
		std::cout << Quaternion(1, 2, 3, 15).XYZ() << endl;
		//cout << vec3(1, 1, 1).multiply(2) << std::endl;
		std::cout << vec3(1, 1, 1).add(vec2(1, 1)) << endl;
		std::cout << vec4(1, 1, 1, 1)*vec3(10, 5, 15) << endl;
		Quaternion q(0, 0, 0, 0);
		std::cout << q.fromAxis(vec3(0, 0, 1), 45).toAxis() << endl;
		mat4 mat(15.0f);
		std::cout << mat;
		std::cout << mat.multiply(mat4(2.0f)) << endl;
		std::cout << mat.translation(2.0f) << endl;
		std::cout << mat4::orthographic(0, 800, 0, 800, 0.1, 100) << endl;
		std::cout << mat4::perspective(0, 800, 0, 800, 0.1, 100) << endl;
		std::cout << mat4::perspective(45.0f, 8, 0.1, 100) << endl;
		std::cout << vec3(1, 2, 3).multiply(mat4(2.0f)) << endl;
		mat4 lol(20.0f);
		std::cout << mat4(lol.elements) << endl;
		Quaternion quater;
		std::cout << quater.fromAxis(vec3(1,3,0.5).normalized(),toRadians(1)) << endl;
		std::cout << quater.Rotate(vec3(1,0,1)) << std::endl;
		std::cout << quater.toMatrix() << endl;
		std::cout << vec3(2, 3, 4).cross(vec3(5,6,7)) << std::endl;
	}
#pragma region Sources
	const GLchar* vs_source = R"(
#version 120

attribute vec3 position;
attribute vec3 vertColor;
varying vec3 outColor;
uniform mat4 model_matrix;
void main()
{
outColor = vertColor;
gl_Position = vec4(position,1.0)*model_matrix;
}
)";
	const GLchar* fs_source = R"(
#version 120

varying vec3 outColor;
		void main()
{
gl_FragColor = vec4(outColor,1.0);
}
)"; 
#pragma endregion
	Shader* shader = Shader::CreateFromFile("vs.txt", "fs.txt"); //new Shader(vs_source,fs_source);
	std::cout << shader->getUniformID("model_matrix") << std::endl;
//#define CUBE
#ifndef CUBE
	//GLfloat vertices[] = {-0.5f,-0.5f,0,0.8f,0.8f,0.8f,0.5f,-0.5f,0,0.8f,0.8f,0.8,0,0.5f,0,1.0f,1.0f,1.0f};
	//GLfloat vertices[] = {-0.5f,-0.5f,0,0.1f,0.1f,0.1f,0.5f,-0.5f,0,0.9f,0.1f,0.1f,0,0.5f,0,0.5f,0.5f,0.1f};
	GLfloat vertices[] = { -0.5f,-0.5f,0,0.0f,0.0f,0.0f,0.5f,-0.5f,0,1.0f,0.0f,0.0f,0.5f,0.5f,0,1.0f,1.0f,0.0f,-0.5f,0.5f,0,0.0f,1.0f,0.0f};
	GLuint indices[] = { 0,1,2,2,3,0 };
	VertexBufferLayout layout;
	layout.pushAttrib<float>("position", 3,GL_FALSE);
	layout.pushAttrib<float>("vertColor", 3,GL_FALSE);
	float ini = glfwGetTime();
	Mesh* Triangle = Mesh::CreateFromOBJFile("stanford_bunny.txt");//new Mesh(new VertexBuffer(&vertices[0], 24, layout), new IndexBuffer(indices, 6), GL_TRIANGLES, GL_UNSIGNED_INT);
	std::cout << "Time to Load OBJ File: " << (glfwGetTime() - ini) << "ms" << std::endl;
#else
	GLfloat vertices[] = { -0.5f,0.5f,-0.5f,0.5f,0.5f,-0.5f,0.5f,-0.5f,-0.5f,-0.5f,-0.5f,-0.5f,
						  -0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,-0.5f,0.5f,-0.5f,-0.5f,0.5f };
	GLuint indexes[] = { 0,1,2,0,3,2,5,6,2,2,1,5,5,4,7,7,6,5,0,4,7,7,3,0,3,2,6,6,7,3,5,1,0,0,4,5 };
#endif
	//VertexArray* vao = new VertexArray();
	//std::cout << "VAO" << std::endl;
#ifdef CUBE
//	GLfloat Cubevertices[] = { -0.5f,0.5f,-0.5f,0.5f,0.5f,-0.5f,0.5f,-0.5f,-0.5f,-0.5f,-0.5f,-0.5f,
		//-0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,0.5f,-0.5f,0.5f,-0.5f,-0.5f,0.5f };
	//GLuint Cubeindexes[] = { 0,1,2,0,3,2,5,6,2,2,1,5,5,4,7,7,6,5,0,4,7,7,3,0,3,2,6,6,7,3,5,1,0,0,4,5 };
	//Mesh* Cube = new Mesh(new VertexBuffer(Cubevertices, 3, 24), new IndexBuffer(Cubeindexes, 36));
	Mesh* Cube = new Mesh(new VertexBuffer(vertices,3,24),new IndexBuffer(indexes, 36));
#endif
	//vao->addBuffer(new VertexBuffer(vertices, 3, 24));
#ifdef CUBE
#endif
	Quaternion quat;
	double angle = 0;
	//glUniform4f(1,1.0f,1.0f,1.0f,1.0f);
	double last_tick = glfwGetTime();
	double last_time = last_tick;
	double initial_time = last_tick;
	double frame_sum=0;
	int fps = 0;
	glEnable(GL_DEPTH_TEST);
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	shader->bind();
	/*
	Bitmap* bitmap = new Bitmap("img_test.bmp");
	GLuint texture;
	glGenTextures(1, &texture);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, bitmap->getWidth(), bitmap->getHeight(), 0, GL_RGB, GL_UNSIGNED_BYTE, bitmap->getData());
	system("PAUSE");
	delete bitmap;
	*/
	while (!GameWindow.isClosed())
	{
		frame_sum += (glfwGetTime() - last_tick);
		double current_time = glfwGetTime();
		angle += 90 * (current_time - last_tick);
		last_tick = glfwGetTime();
		float aspect_ratio = ((float)800 / (float)600);
		glUniformMatrix4fv(shader->getUniformID("model_matrix"), 1, 0,mat4::rotation(vec3(0 , 1, 0).normalized(), angle).elements);
		glUniformMatrix4fv(shader->getUniformID("pvm_matrix"), 1, 0, mat4::perspective(45.0f, aspect_ratio, 0.1f, 100.0f)
			.multiply(mat4::translation(vec3(0, 0, 3.3f))).multiply(mat4::rotation(vec3(0, 1, 0).normalized(), angle)).elements);
		if (current_time - last_time >= 1)
		{
			std::cout << "FPS: " << fps << " Average Frame Time: " << (frame_sum * 1000 / fps) << "ms" << std::endl;
			fps = 0;
			frame_sum = 0;
			last_time = current_time;
		}
		GameWindow.clear();
		//vao->bind();
#ifndef CUBE
//glDrawArrays(GL_TRIANGLES, 0, 3);
   // glDrawArrays(Triangle->getTopology(), 0, Triangle->verticesCount());

			//Triangle->getVertexBuffer()->bind();
			//Triangle->getIndexBuffer()->bind();
			Triangle->getVertexBuffer()->bind();
			Triangle->getIndexBuffer()->bind();
			glDrawElements(Triangle->getTopology(), Triangle->indicesCount(), Triangle->getIndicesType(), NULL);
			Triangle->getVertexBuffer()->unbind();
			Triangle->getIndexBuffer()->unbind();
			//Triangle->getIndexBuffer()->unbind();
			//Triangle->getVertexBuffer()->unbind();
#else
	  Cube->getVertexBuffer()->bind();
	  Cube->getIndexBuffer()->bind();
	  glDrawElements(Cube->getTopology(), Cube->indicesCount(), Cube->getIndicesType(), NULL);
	  Cube->getIndexBuffer()->unbind();
	  Cube->getVertexBuffer()->unbind();
#endif
	  //vao->unbind();
	  GameWindow.update();
	  ++fps;
  }
 //delete vao;
  delete Triangle;
	return 0;
}
