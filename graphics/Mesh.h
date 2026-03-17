#pragma once
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include <iostream>
namespace GameEnginePrototype { namespace graphics {
class Mesh {
private:
	VertexBuffer* const v_buffer;
	IndexBuffer* const i_buffer;
	GLenum Topology, IndicesType;
public:
	Mesh(VertexBuffer* vbo, IndexBuffer* ibo, GLenum MeshTopology, GLenum IndicesType);
	Mesh(VertexBuffer* vbo, IndexBuffer* ibo);
	~Mesh();
	void bind() const;
	void unbind() const;
	inline GLuint verticesCount() const { return v_buffer->getSize() / 3; }
	inline GLuint indicesCount() const { return i_buffer->getSize(); }
	inline GLenum getTopology() const { return Topology; }
	inline GLenum getIndicesType() const { return IndicesType; }
	inline VertexBuffer* getVertexBuffer() const { return v_buffer; }
	inline IndexBuffer* getIndexBuffer() const { return i_buffer; }
	static Mesh* CreateFromOBJFile(const char* file_path);
};
}
}