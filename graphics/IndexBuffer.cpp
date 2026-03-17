#include "IndexBuffer.h"
#pragma region Constructors
//Constructors used by IndexBuffer class Instancing.
IndexBuffer::IndexBuffer(const GLuint* data, const GLuint& data_size)
{
	glGenBuffers(1, &handler);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handler);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, data_size * sizeof(GLuint), data, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	size = data_size;
}

IndexBuffer::~IndexBuffer()
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	glDeleteBuffers(1, &handler);
}
#pragma endregion
#pragma region Binding
//Methods used to bind and/or unbind the Index Buffer Object (IBO)(or Elements Buffer Object (EBO)).
inline void IndexBuffer::bind() const
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handler);
}
inline void IndexBuffer::unbind() const
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
#pragma endregion
