#pragma once
#include "Shader.h"
#include <vector>

struct VertexAttrib
{
		GLuint  attribute_location,attribute_size;
		GLenum  attribute_data_type;
		GLvoid* attribute_ptr;
		GLboolean normalized_data;
};

class VertexBufferLayout
{
private:
	GLsizei attribs_total_size=0;
	std::vector<VertexAttrib> m_attribs;
	void pushAttrib(const std::string& attribute_name, unsigned int attrib_element_size, unsigned int attrib_size,GLenum data_type,GLboolean normalized);
public:
	template<typename T>
	void pushAttrib(const std::string& attribute_name, GLuint attrib_size, GLboolean normalized);
	template <>
	void pushAttrib<float>(const std::string& attribute_name,GLuint attrib_size, GLboolean normalized) { pushAttrib(attribute_name, sizeof(GLfloat), attrib_size,GL_FLOAT,normalized); }
	const std::vector<VertexAttrib>& getAttribs() const { return m_attribs; }
	unsigned int getAttribsTotalSize() const { return attribs_total_size; }
};