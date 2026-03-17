#pragma once
#include <gl\glew.h>
class Buffer
{
protected:
	 GLuint handler; //A Handler that stores the ID of the Generated Buffer.
	 GLuint size; //The Size of The Buffer (Number of Elements)
public:
#pragma region Binding
 //Methods used to bind and/or unbind the buffer
	virtual void bind() const=0;
	virtual void unbind() const=0;
	inline const GLuint& getSize() const { return size; }
#pragma endregion
};

