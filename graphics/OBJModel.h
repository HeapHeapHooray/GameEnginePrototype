#pragma once
#include <vector>
#include "VertexBufferLayout.h"
struct OBJModel
{
public:
	std::vector<float> vertices_positions;
	std::vector<float> vertices_normals;
	std::vector<unsigned int> indices;
	void calculateNormals();
	const void* getBufferData();
    unsigned int getBufferElementsCount() const;
    unsigned int getBufferSize() const;
    VertexBufferLayout getBufferLayout() const;
private:
	std::vector<unsigned char> bufferData;
	template <typename T>
	void pushToBufferData(T data) 
	{
		unsigned char bytes[4];
		memcpy_s(bytes, sizeof(int),&data, 4);
		bufferData.push_back(bytes[0]);
		bufferData.push_back(bytes[1]);
		bufferData.push_back(bytes[2]);
		bufferData.push_back(bytes[3]);
	}
};
