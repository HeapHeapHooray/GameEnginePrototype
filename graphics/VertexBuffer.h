#pragma once
#include "Buffer.h"
#include "VertexBufferLayout.h"
class VertexBuffer : public Buffer
{
	//GLushort attribute_size; //Number of elements of a vertex attribute.
	VertexBufferLayout m_layout;
public:
#pragma region Constructors
//Constructors used by VertexBuffer class Instancing
	VertexBuffer(const void* data, const GLuint& data_size, VertexBufferLayout& layout);
	VertexBuffer(const void* data, const GLuint& elements_count, const GLuint& buffer_size, VertexBufferLayout& layout);
	VertexBuffer(const void* data, const GLuint& data_size);
	~VertexBuffer();
#pragma endregion
#pragma region Binding
//Methods used to bind and/or unbind the Vertex Buffer Object (VBO).
	inline void bind() const;
	inline void unbind() const;
#pragma endregion
	inline void setLayout(VertexBufferLayout& layout) { m_layout = layout; }
};

