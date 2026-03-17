#include "vec3.h"
#include "mat4.h"
namespace GameEnginePrototype { namespace maths {
#pragma region Math
  //Commonly Used Vectors Math Operation
	vec3& vec3::add(const vec3& add) //Simple Vector Addition Math Operation.
	{
		x += add.x;
		y += add.y;
		z += add.z;
		return *this;
	}
	vec3& vec3::add(const vec2& add) //Simple Vector3 and Vector2 Addition Math Operation.
	{
		x += add.x;
		y += add.y;
		return *this;
	}
	vec3& vec3::subtract(const vec3& sub) //Simple Vector Subtraction Math Operation.
	{
		x -= sub.x;
		y -= sub.y;
		z -= sub.z;
		return *this;
	}
	vec3& vec3::subtract(const vec2& sub) //Simple Vector3 and Vector2 Subtraction Math Operation.
	{
		x -= sub.x;
		y -= sub.y;
		return *this;
	}
	vec3& vec3::multiply(const vec3& mult) //Simple Vector Multiply Math Operation.
	{
		x *= mult.x;
		y *= mult.y;
		z *= mult.z;
		return *this;
	}
	vec3& vec3::multiply(const vec2& mult) //Simple Vector3 and Vector2 Multiply Math Operation.
	{
		x *= mult.x;
		y *= mult.y;
		return *this;
	}

	vec3& vec3::divide(const vec3& div) //Simple Vector Divide Math Operation.
	{
		x /= div.x;
		y /= div.y;
		z /= div.z;
		return *this;
	}
	vec3& vec3::divide(const vec2& div) //Simple Vector3 and Vector2 Divide Math Operation.
	{
		x /= div.x;
		y /= div.y;
		return *this;
	}
	vec3& vec3::multiply(const float& mult) //Simple Vector by Scalar Multiply Math Operation.
	{
		x *= mult;
		y *= mult;
		z *= mult;
		return *this;
	}
	vec3& vec3::divide(const float& div) //Simple Vector by Scalar Divide Math Operation.
	{
		x /= div;
		y /= div;
		z /= div;
		return *this;
	}
	vec3& vec3::multiply(const mat4& mult) //Simple Vector by Matrix4 Multiply Math Operation.
	{
		x = mult.elements[0] * x + mult.elements[1] * y + mult.elements[2] * z + mult.elements[3];
		y = mult.elements[4] * x + mult.elements[5] * y + mult.elements[6] * z + mult.elements[7];
		z = mult.elements[8] * x + mult.elements[9] * y + mult.elements[10] * z + mult.elements[11];
		return *this;
	}
	vec3 vec3::cross(const vec3& vec) const //Simple Vector Crossing Binary Operation.
	{
		return vec3(y*vec.z-z*vec.y,z*vec.x-x*vec.z,x*vec.y-y*vec.x); // <ay.bz-az.by,az.bx-ax.bz,ax.by-ay.bx>
	}
#pragma endregion
}
}