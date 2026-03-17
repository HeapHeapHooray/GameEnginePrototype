#include "OBJModel.h"
#include "../maths/vec3.h"
using GameEnginePrototype::maths::vec3;
void OBJModel::calculateNormals()
{
  vertices_normals.clear();
  std::vector<std::vector<vec3>> Normals(vertices_positions.size() / 3);
  for (unsigned int i = 0; i < indices.size(); i += 3)
  {
  	const vec3 faceNormal = vec3::getTriangleNormal(vec3(vertices_positions[indices[i] * 3], vertices_positions[indices[i] * 3 + 1], vertices_positions[indices[i] * 3 + 2]),
  		                                            vec3(vertices_positions[indices[i + 1] * 3], vertices_positions[indices[i + 1] * 3 + 1], vertices_positions[indices[i + 1] * 3 + 2]),
  		                                            vec3(vertices_positions[indices[i + 2] * 3], vertices_positions[indices[i + 2] * 3 + 1], vertices_positions[indices[i + 2] * 3 + 2]));
  	Normals[indices[i]].push_back(faceNormal);
  	Normals[indices[i + 1]].push_back(faceNormal);
  	Normals[indices[i + 2]].push_back(faceNormal);
  }
  for (unsigned int i = 0; i < Normals.size(); i++)
  {
  	vec3 sum;
  	for (vec3& vec : Normals[i])
  		sum += vec;
  	sum = sum.normalized();
  	vertices_normals.push_back(sum.x);
  	vertices_normals.push_back(sum.y);
  	vertices_normals.push_back(sum.z);
  }
}
const void* OBJModel::getBufferData()
{
bufferData.clear();
if(vertices_normals.size())
for (unsigned int i = 0; i < vertices_positions.size(); i += 3)
{
	pushToBufferData(vertices_positions[ i ]);
	pushToBufferData(vertices_positions[i+1]);
	pushToBufferData(vertices_positions[i+2]);
	pushToBufferData(vertices_normals[ i ]);
	pushToBufferData(vertices_normals[i+1]);
	pushToBufferData(vertices_normals[i+2]);
}
else
for (unsigned int i = 0; i < vertices_positions.size(); i += 3)
{
	pushToBufferData(vertices_positions[ i ]);
	pushToBufferData(vertices_positions[i+1]);
	pushToBufferData(vertices_positions[i+2]);
}
	return &bufferData[0];
}
unsigned int OBJModel::getBufferElementsCount() const
{
	return (vertices_positions.size()+vertices_normals.size());
}
unsigned int OBJModel::getBufferSize() const
{
	return sizeof(float)*(vertices_positions.size() + vertices_normals.size());
}
VertexBufferLayout OBJModel::getBufferLayout() const
{
	VertexBufferLayout layout;
	layout.pushAttrib<float>("position", 3, GL_FALSE);
	if (vertices_normals.size())
	layout.pushAttrib<float>("normal", 3, GL_FALSE);
	return layout;
}