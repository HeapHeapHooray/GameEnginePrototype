#pragma once
#include <iostream>
namespace GameEnginePrototype { namespace maths {
struct mat4;
struct vec2
{
	float x, y; //Vec2 Elements.
#pragma region Constructors
  //Constructors Used by Vec2 Class Instancing.
	vec2() = default;
	vec2(const float& scalar) :x(scalar), y(scalar) {}
	vec2(const float& x, const float& y) :x(x), y(y) {}
#pragma endregion
#pragma region Math
  //Commonly Used Vectors Math Operation. More Details in "vec2.cpp" file.
	vec2& add(const vec2& add);
	vec2& subtract(const vec2& sub);
	vec2& multiply(const vec2& mult);
	vec2& divide(const vec2& div);
	vec2& multiply(const float& mult);
	vec2& divide(const float& div);
	vec2& multiply(const mat4& mult);
	inline vec2 normalized() const { return *this / magnitude(); } //Vector Normalization. -> vector/vector.Length()
	inline float magnitude() const { return sqrtf(x*x + y*y); } //returns Vector Magnitude(Length).
	inline float sum()       const { return x + y; } //returns the sum of all the elements in the Vector.
	inline float abs_sum()   const { return fabsf(x) + fabsf(y); } //returns the sum of all the absolute values of the elements in the Vector.
	inline static float distance(const vec2& left, const vec2& right) { return (fabsf(left.x - right.x) + fabsf(left.y - right.y)); } //returns the Distance between two Vectors.
#pragma endregion
#pragma region Operators
  //Commonly used Vector´s Operators.
	friend vec2  operator+(vec2 left, const vec2& right) { return left.add(right); }
	friend vec2  operator-(vec2 left, const vec2& right) { return left.subtract(right); }
	friend vec2  operator*(vec2 left, const vec2& right) { return left.multiply(right); }
	friend vec2  operator/(vec2 left, const vec2& right) { return left.divide(right); }
	friend vec2  operator*(vec2 left, const float& right) { return left.multiply(right); }
	friend vec2  operator*(const float& left, vec2 right) { return right.multiply(left); }
	friend vec2  operator/(vec2 left, const float& right) { return left.divide(right); }
	friend vec2  operator/(const float& left, vec2 right) { return right.divide(left); }
	friend vec2  operator*(vec2 left, const mat4& right) { return left.multiply(right); }
	friend vec2  operator*(const mat4& left, vec2 right) { return right.multiply(left); }
	vec2& operator+=(const vec2& addto) { return add(addto); }
	vec2& operator-=(const vec2& sub) { return subtract(sub); }
	vec2& operator*=(const vec2& mult) { return multiply(mult); }
	vec2& operator/=(const vec2& div) { return divide(div); }
	vec2& operator*=(const float& mult) { return multiply(mult); }
	vec2& operator/=(const float& div) { return divide(div); }
	vec2& operator*=(const mat4& mat) { return multiply(mat); }
	bool operator==(const vec2& equalto)  const { return (x == equalto.x) && (y == equalto.y); } //Boolean Comparison of two Vectors equality. 
	bool operator!=(const vec2& notequal) const { return (x != notequal.x) || (y != notequal.y);/* !(*this == notequal) */ } //Boolean Comparison  of two Vectors inequality.
	friend std::ostream& operator<<(std::ostream& stream, const vec2& vec) { return stream << "vec2(" << vec.x << "," << vec.y << ")"; } //Used to Output Vector´s Elements with "ostream" class.
#pragma endregion
};
}
}

