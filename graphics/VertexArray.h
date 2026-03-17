#pragma once
#include "Buffer.h"
#include <vector>
class VertexArray //A Class that abstracts Vertex Array Objects(VAOs).
{
	GLuint handler; //A Handler that stores the ID of the generated Vertex Array Object(VAO).
	std::vector<const Buffer*> buffers; //A STL Container that stores pointers to buffers assigned to the VAO.
public:
#pragma region Constructors
//Constructors used by VertexArray class Instancing.
	VertexArray();
	~VertexArray();
#pragma endregion
#pragma region Binding
//Methods used to bind and/or unbind the Vertex Array Object (VAO).
	void bind() const;
	void unbind() const;
#pragma endregion
	void addBuffer(const Buffer* buffer);
};

