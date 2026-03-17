#pragma once
#include "Buffer.h"
struct IndexBuffer : public Buffer
{
#pragma region Constructors
	//Constructors used by IndexBuffer class Instancing
	IndexBuffer(const GLuint* data,const GLuint& data_size);
	~IndexBuffer();
#pragma endregion
#pragma region Binding
	//Methods used to bind and/or unbind the Index Buffer Object (IBO)(or Elements Buffers Object (EBO)).
	inline void bind() const;
	inline void unbind() const;
#pragma endregion
};

