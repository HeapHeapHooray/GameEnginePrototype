#include "Mesh.h"
#include "OBJLoader.h"
namespace GameEnginePrototype { namespace graphics {
Mesh::Mesh(VertexBuffer* vbo, IndexBuffer* ibo, GLenum MeshTopology, GLenum TypeOfIndices) :v_buffer(vbo), i_buffer(ibo)
{
	Topology = MeshTopology;
	IndicesType = TypeOfIndices;
}
Mesh::Mesh(VertexBuffer* vbo, IndexBuffer* ibo) : v_buffer(vbo), i_buffer(ibo)
{
	Topology = GL_TRIANGLES;
	IndicesType = GL_UNSIGNED_INT;
}
Mesh::~Mesh()
{
	delete v_buffer;
	delete i_buffer;
}
void Mesh::bind() const
{
	v_buffer->bind();
	i_buffer->bind();
}
void Mesh::unbind() const
{
	i_buffer->unbind();
	v_buffer->unbind();
}
Mesh* Mesh::CreateFromOBJFile(const char* file_path)
{
	OBJModel* model = loadOBJFile(file_path);
	Mesh* mesh = new Mesh(new VertexBuffer(model->getBufferData(),model->getBufferElementsCount(),model->getBufferSize(),
		                                   model->getBufferLayout()),
		         new IndexBuffer(&model->indices[0], model->indices.size()), GL_TRIANGLES, GL_UNSIGNED_INT);
	delete model;
	return mesh;
}
}
}