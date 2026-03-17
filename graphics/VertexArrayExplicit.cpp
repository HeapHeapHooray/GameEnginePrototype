#include "VertexArrayExplicit.h"

VertexArrayExplicit::~VertexArrayExplicit()
{
	for (unsigned char i = 0; i < buffers.size(); i++)
	 delete buffers[i];
}
void VertexArrayExplicit::addBuffer(const Buffer* buffer)
{
	buffers.push_back(buffer);
}
void VertexArrayExplicit::bind() const
{
	for (unsigned char i = 0; i < buffers.size(); i++)
    buffers[i]->bind();
}
void VertexArrayExplicit::unbind() const
{
	for (unsigned char i = 0; i < buffers.size(); i++)
    buffers[i]->unbind();
}

