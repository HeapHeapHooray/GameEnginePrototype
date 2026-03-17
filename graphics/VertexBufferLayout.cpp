#include "VertexBufferLayout.h"
#include <iostream>
void VertexBufferLayout::pushAttrib(const std::string& attribute_name, unsigned int attrib_element_size, unsigned int attrib_size,GLenum data_type, GLboolean normalized)
{
	VertexAttrib attribute;
	attribute.attribute_location = glGetAttribLocation(3,&attribute_name[0]);
	attribute.attribute_size = attrib_size;
	attribute.attribute_data_type = data_type;
	attribute.normalized_data = normalized;
	attribute.attribute_ptr = (GLvoid*)(attribs_total_size);
	m_attribs.push_back(attribute);
	attribs_total_size += attrib_size*attrib_element_size;
	std::cout << "Attribs Total Size: " << attribs_total_size << std::endl;
}
