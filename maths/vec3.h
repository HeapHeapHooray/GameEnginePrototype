#pragma once
#include <iostream>
#include "vec2.h"
namespace GameEnginePrototype { namespace maths {
struct mat4;
struct vec3
{
  float x, y, z; //Vec3 Elements.
#pragma region Constructors
  //Constructors Used by Vec3 Class Instancing.
	vec3() = default;
	vec3(const float& scalar) :x(scalar), y(scalar), z(scalar) {}
	vec3(const float& x, const float& y, const float& z) :x(x), y(y), z(z) {}
	vec3(const vec2& vec) :x(vec.x), y(vec.y), z(0) {}
	vec3(const vec2& vec, const float& z) :x(vec.x), y(vec.y), z(z) {}
	vec3(const float& x, const vec2& vec) :x(x), y(vec.x), z(vec.y) {}
#pragma endregion
#pragma region Math
  //Commonly Used Vectors Math Operation. More Details in "vec3.cpp" file.
	vec3& add(const vec3& add);
	vec3& add(const vec2& add);
	vec3& subtract(const vec3& sub);
	vec3& subtract(const vec2& sub);
	vec3& multiply(const vec3& mult);
	vec3& multiply(const vec2& mult);
	vec3& divide(const vec3& div);
	vec3& divide(const vec2& div);
	vec3& multiply(const float& mult);
	vec3& divide(const float& div);
	vec3& multiply(const mat4& mult);
	vec3  cross(const vec3& vec) const;
	inline vec2 XY()         const { return vec2(x, y); }
	inline vec2 YZ()         const { return vec2(y, z); }
	inline vec3 normalized() const { return *this / magnitude(); } //Vector Normalization. -> vector/vector.Length()
	inline float magnitude() const { return sqrtf(x*x + y*y + z*z); } //returns Vector Magnitude(Length).
	inline float sum()       const { return x + y + z; } //returns the sum of all the elements in the Vector.
	inline float abs_sum()   const { return fabsf(x) + fabsf(y) + fabsf(z); } //returns the sum of all the absolute values of the elements in the Vector.
	inline static float distance(const vec3& left, const vec3& right) { return (fabsf(left.x - right.x) + fabsf(left.y - right.y) + fabsf(left.z - right.z)); } //returns the Distance between two Vectors.
#pragma endregion
#pragma region Operators
  //Commonly used Vector´s Operators.
	friend vec3  operator+(vec3 left, const vec3& right) { return left.add(right); }
	friend vec3  operator+(vec3 left, const vec2& right) { return left.add(right); }
	friend vec3  operator-(vec3 left, const vec3& right) { return left.subtract(right); }
	friend vec3  operator-(vec3 left, const vec2& right) { return left.subtract(right); }
	friend vec3  operator*(vec3 left, const vec3& right) { return left.multiply(right); }
	friend vec3  operator*(vec3 left, const vec2& right) { return left.multiply(right); }
	friend vec3  operator/(vec3 left, const vec3& right) { return left.divide(right); }
	friend vec3  operator/(vec3 left, const vec2& right) { return left.divide(right); }
	friend vec3  operator*(vec3 left, const float& right) { return left.multiply(right); }
	friend vec3  operator*(const float& left, vec3 right) { return right.multiply(left); }
	friend vec3  operator/(vec3 left, const float& right) { return left.divide(right); }
	friend vec3  operator/(const float& left, vec3 right) { return right.divide(left); }
	friend vec3  operator*(vec3 left, const mat4& right) { return left.multiply(right); }
	friend vec3  operator*(const mat4& left, vec3 right) { return right.multiply(left); }
	vec3& operator+=(const vec3& addto) { return add(addto); }
	vec3& operator+=(const vec2& addto) { return add(addto); }
	vec3& operator-=(const vec3& sub) { return subtract(sub); }
	vec3& operator-=(const vec2& sub) { return subtract(sub); }
	vec3& operator*=(const vec3& mult) { return multiply(mult); }
	vec3& operator*=(const vec2& mult) { return multiply(mult); }
	vec3& operator/=(const vec3& div) { return divide(div); }
	vec3& operator/=(const vec2& div) { return divide(div); }
	vec3& operator*=(const float& mult) { return multiply(mult); }
	vec3& operator/=(const float& div) { return divide(div); }
	vec3& operator*=(const mat4& mat) { return multiply(mat); }
	bool operator==(const vec3& equalto)  const { return (x == equalto.x) && (y == equalto.y) && (z == equalto.z); } //Boolean Comparison of two Vectors equality. 
	bool operator!=(const vec3& notequal) const { return (x != notequal.x) || (y != notequal.y) || (z != notequal.z);/* !(*this == notequal) */ } //Boolean Comparison  of two Vectors inequality.
	friend std::ostream& operator<<(std::ostream& stream, const vec3& vec) { return stream << "vec3(" << vec.x << "," << vec.y << "," << vec.z << ")"; } //Used to Output Vector´s Elements with "ostream" class.
#pragma endregion
inline static vec3 getTriangleNormal(const vec3& vA, const vec3& vB, const vec3& vC)
{
	return (vB - vA).cross(vC - vA).normalized();
}
};
}
}

