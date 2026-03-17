#include "vec4.h"
#include "mat4.h"
namespace GameEnginePrototype { namespace maths {
#pragma region Math
  //Commonly Used Vectors Math Operation
	vec4& vec4::add(const vec4& add) //Simple Vector Addition Math Operation.
	{
		x += add.x;
		y += add.y;
		z += add.z;
		w += add.w;
		return *this;
	}
	vec4& vec4::add(const vec2& add) //Simple Vector4 and Vector2 Addition Math Operation.
	{
		x += add.x;
		y += add.y;
		return *this;
	}
	vec4& vec4::add(const vec3& add) //Simple Vector4 and Vector3 Addition Math Operation.
	{
		x += add.x;
		y += add.y;
		z += add.z;
		return *this;
	}
	vec4& vec4::subtract(const vec4& sub) //Simple Vector Subtraction Math Operation.
	{
		x -= sub.x;
		y -= sub.y;
		z -= sub.z;
		w -= sub.w;
		return *this;
	}
	vec4& vec4::subtract(const vec2& sub) //Simple Vector4 and Vector2 Subtraction Math Operation.
	{
		x -= sub.x;
		y -= sub.y;
		return *this;
	}
	vec4& vec4::subtract(const vec3& sub) //Simple Vector4 and Vector3 Subtraction Math Operation.
	{
		x -= sub.x;
		y -= sub.y;
		z -= sub.z;
		return *this;
	}
	vec4& vec4::multiply(const vec4& mult) //Simple Vector Multiply Math Operation.
	{
		x *= mult.x;
		y *= mult.y;
		z *= mult.z;
		w *= mult.w;
		return *this;
	}
	vec4& vec4::multiply(const vec2& mult) //Simple Vector4 and Vector2 Multiply Math Operation.
	{
		x *= mult.x;
		y *= mult.y;
		return *this;
	}
	vec4& vec4::multiply(const vec3& mult) //Simple Vector4 and Vector3 Multiply Math Operation.
	{
		x *= mult.x;
		y *= mult.y;
		z *= mult.z;
		return *this;
	}

	vec4& vec4::divide(const vec4& div) //Simple Vector Divide Math Operation.
	{
		x /= div.x;
		y /= div.y;
		z /= div.z;
		w /= div.w;
		return *this;
	}
	vec4& vec4::divide(const vec2& div) //Simple Vector4 and Vector2 Divide Math Operation.
	{
		x /= div.x;
		y /= div.y;
		return *this;
	}
	vec4& vec4::divide(const vec3& div) //Simple Vector4 and Vector3 Divide Math Operation.
	{
		x /= div.x;
		y /= div.y;
		z /= div.z;
		return *this;
	}
	vec4& vec4::multiply(const float& mult) //Simple Vector by Scalar Multiply Math Operation.
	{
		x *= mult;
		y *= mult;
		z *= mult;
		w *= mult;
		return *this;
	}

	vec4& vec4::divide(const float& div) //Simple Vector by Scalar Divide Math Operation.
	{
		x /= div;
		y /= div;
		z /= div;
		w /= div;
		return *this;
	}

	vec4& vec4::multiply(const mat4& mult) //Simple Vector by Matrix4 Multiply Math Operation.
	{
		x = mult.elements[0] * x + mult.elements[1] * y + mult.elements[2] * z + mult.elements[3] * w;
		y = mult.elements[4] * x + mult.elements[5] * y + mult.elements[6] * z + mult.elements[7] * w;
		z = mult.elements[8] * x + mult.elements[9] * y + mult.elements[10] * z + mult.elements[11] * w;
		w = mult.elements[12] * x + mult.elements[13] * y + mult.elements[14] * z + mult.elements[15] * w;
		return *this;
	}
#pragma endregion
}
}