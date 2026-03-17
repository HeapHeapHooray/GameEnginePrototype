#pragma once
#include "Buffer.h"
#include <vector>
class VertexArrayExplicit //A Class that abstracts Buffers Bindings to machines that dont have support to Vertex Arrays (probably under OpenGL 2.0). NOTE: Consider Recreating this class.
{
	std::vector<const Buffer*> buffers; //A STL Container that stores pointers to buffers assigned to the VAO.
public:
	~VertexArrayExplicit();
	void addBuffer(const Buffer* buffer);
	void bind() const;
	void unbind() const;
};
