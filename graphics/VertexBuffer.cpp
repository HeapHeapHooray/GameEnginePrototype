#include "VertexBuffer.h"

#pragma region Constructors
//Constructors used by VertexBuffer class Instancing.
VertexBuffer::VertexBuffer(const void* data, const GLuint& data_size,VertexBufferLayout& layout)
{
	glGenBuffers(1, &handler);
	glBindBuffer(GL_ARRAY_BUFFER, handler);
	glBufferData(GL_ARRAY_BUFFER, data_size*sizeof(GLfloat), data, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	m_layout = layout;
	size = data_size;
}
VertexBuffer::VertexBuffer(const void* data, const GLuint& elements_count, const GLuint& buffer_size,VertexBufferLayout& layout)
{
	glGenBuffers(1, &handler);
	glBindBuffer(GL_ARRAY_BUFFER, handler);
	glBufferData(GL_ARRAY_BUFFER,buffer_size, data, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	m_layout = layout;
	size = elements_count;
}
VertexBuffer::VertexBuffer(const void* data, const GLuint& data_size)
{
	glGenBuffers(1, &handler);
	glBindBuffer(GL_ARRAY_BUFFER, handler);
	glBufferData(GL_ARRAY_BUFFER, data_size * sizeof(GLfloat), data, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	size = data_size;
}
VertexBuffer::~VertexBuffer()
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glDeleteBuffers(1,&handler);
}
#pragma endregion
#pragma region Binding
//Methods used to bind and/or unbind the Vertex Buffer Object (VBO).
inline void VertexBuffer::bind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, handler);
	const std::vector<VertexAttrib>& attributes = m_layout.getAttribs();
	const unsigned int totalAttribsSize = m_layout.getAttribsTotalSize();
	const unsigned char attributesCount = attributes.size();
	for (unsigned char i = 0; i < attributesCount; i++) 
	{
      const VertexAttrib& attribute = attributes[i];
	  glVertexAttribPointer(attribute.attribute_location, attribute.attribute_size, attribute.attribute_data_type, 
      attribute.normalized_data,totalAttribsSize, attribute.attribute_ptr);
      glEnableVertexAttribArray(i);
	}
}
inline void VertexBuffer::unbind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}
#pragma endregion


