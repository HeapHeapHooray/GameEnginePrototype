#include "vec2.h"
#include "mat4.h"
namespace GameEnginePrototype { namespace maths {
#pragma region Math
  //Commonly Used Vectors Math Operation
	vec2& vec2::add(const vec2& add) //Simple Vector Addition Math Operation.
	{
		x += add.x;
		y += add.y;
		return *this;
	}

	vec2& vec2::subtract(const vec2& sub) //Simple Vector Subtraction Math Operation.
	{
		x -= sub.x;
		y -= sub.y;
		return *this;
	}
	vec2& vec2::multiply(const vec2& mult) //Simple Vector Multiply Math Operation.
	{
		x *= mult.x;
		y *= mult.y;
		return *this;
	}

	vec2& vec2::divide(const vec2& div) //Simple Vector Divide Math Operation.
	{
		x /= div.x;
		y /= div.y;
		return *this;
	}

	vec2& vec2::multiply(const float& mult) //Simple Vector by Scalar Multiply Math Operation.
	{
		x *= mult;
		y *= mult;
		return *this;
	}
	vec2& vec2::divide(const float& div) //Simple Vector by Scalar Divide Math Operation.
	{
		x /= div;
		y /= div;
		return *this;
	}

	vec2& vec2::multiply(const mat4& mult) //Simple Vector by Matrix4 Multiply Math Operation.
	{
		x = mult.elements[0] * x + mult.elements[1] * y + mult.elements[3];
		y = mult.elements[4] * x + mult.elements[5] * y + mult.elements[7];
		return *this;
	}
#pragma endregion
}
}