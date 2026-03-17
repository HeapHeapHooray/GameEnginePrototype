#pragma once
#include <iostream>
#include <maths.h>
namespace GameEnginePrototype { namespace maths {
struct mat4
{
	union
	{
		float elements[16]; //Matrix4´s elements array.
		vec4 rows[4]; //Matrix4´s elements´s rows.
	};
#pragma region Constructors
  //Constructors used by Matrix4 class instancing.
  //TODO: Create More Constructors for Matrix4´s Class, like mat4(ELEMENTS FLOAT ARRAY) and mat4(const mat4& mat).
	mat4(); //Matrix4 default constructor.
	mat4(const mat4& mat) { memcpy(elements, mat.elements, sizeof(mat.elements)); }
	mat4(const float(&elements)[16]) { memcpy(this->elements, elements, sizeof(elements)); }
	mat4(const vec4& row0, const vec4& row1, const vec4& row2, const vec4& row3);
	mat4(const float& diagonal);
	mat4(const vec3& diagonal);
	mat4(const vec4& diagonal);
#pragma endregion
#pragma region Math
  //Math Functions and Operations Used by Matrix4 Class.
  //TODO: Add More Functions IF REQUIRED.
	mat4& multiply(const mat4& mult);
	mat4& multiply(const float& mult);
	mat4& add(const mat4& add);
	mat4& subtract(const mat4& mult);
#pragma region Static
	inline static mat4 Identity() { return mat4(1.0f); } //returns a Identity Matrix (a Matrix that returns the same Matrix that is multiplied by it). NOTE: Consider using memset for this.
	static mat4 translation(const float& translation); //returns a Simple Translation Matrix.
	static mat4 translation(const vec3& translation); //returns a Simple Translation Matrix.
	static mat4 rotation(const vec3& axis, const float& angle); //returns a Rotation Matrix.
	static mat4 orthographic(const float& left, const float& right, const float& bottom, const float& top, const float& near, const float& far); //returns a Orthographic Matrix (a Projection Matrix that doesn´t performs changes in perspective division depending on distance from Origin).
	static mat4 orthographic(const float& right,const float& top, const float& near, const float& far); //returns a Orthographic Matrix (a Projection Matrix that doesn´t performs changes in perspective division depending on distance from Origin).
	static mat4 perspective(const float& left, const float& right, const float& bottom, const float& top, const float& near, const float& far); //returns a Perspective Matrix(a Projection Matrix that performs changes in perspective division to create a three-dimensional effect).
	static mat4 perspective(const float& FOV, const float& aspect_ratio, const float& near, const float& far); //returns a Perspective Matrix using FOV(Field of View) and Aspect Ratio.
#pragma endregion
#pragma endregion
#pragma region Operators
  //Commonly used Matrix4 Operators.
  //TODO: Add More Operators IF REQUIRED.
	inline friend mat4 operator*(mat4 left, const mat4& right) { return left.multiply(right); }
	inline friend mat4 operator*(mat4 left, const float& right) { return left.multiply(right); }
	inline friend mat4 operator+(mat4 left, const mat4& right) { return left.add(right); }
	inline friend mat4 operator-(mat4 left, const mat4& right) { return left.subtract(right); }
	inline mat4& operator*=(const mat4& mult) { return multiply(mult); }
	inline mat4& operator*=(const float& mult) { return multiply(mult); }
	inline mat4& operator+=(const mat4& addto) { return add(addto); }
	inline mat4& operator-=(const mat4& sub) { return subtract(sub); }
	friend std::ostream& operator<<(std::ostream& stream, const mat4& mat);
#pragma endregion
};
}
}
