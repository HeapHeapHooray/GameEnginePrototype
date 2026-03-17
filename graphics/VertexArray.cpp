#include "VertexArray.h"

#pragma region Constructors
//Constructors used by VertexArray class Instancing.
VertexArray::VertexArray()
{
	glGenVertexArrays(1, &handler);
}

VertexArray::~VertexArray()
{
	for (unsigned char i = 0; i < buffers.size(); i++)
		delete buffers[i];
	glDeleteVertexArrays(1, &handler);
}
#pragma endregion
#pragma region Binding
//Methods used to bind and/or unbind the Vertex Array Object (VAO).
void VertexArray::bind() const
{
	glBindVertexArray(handler);
}
void VertexArray::unbind() const
{
	glBindVertexArray(0);
}
#pragma endregion
void VertexArray::addBuffer(const Buffer* buffer)
{
	glBindVertexArray(handler);
	buffer->bind();
	glBindVertexArray(0);
	buffers.push_back(buffer);
}