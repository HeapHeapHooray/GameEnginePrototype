#pragma once
#include <iostream>
#include "vec2.h"
#include "vec3.h"
namespace GameEnginePrototype { namespace maths {
struct mat4;
struct vec4
{
  float x, y, z, w; //Vec4 Elements.
#pragma region Constructors
  //Constructors Used by Vec4 Class Instancing.
	vec4() = default;
	vec4(const float& scalar) :x(scalar), y(scalar), z(scalar), w(scalar) {}
	vec4(const float& x, const float& y, const float& z, const float& w) :x(x), y(y), z(z), w(w) {}
	vec4(const float& x, const float& y, const float& z) :x(x), y(y), z(z), w(0) {}
	vec4(const vec2& vec) :x(vec.x), y(vec.y), z(0), w(0) {}
	vec4(const vec2& vec, const float& z, const float& w) :x(vec.x), y(vec.y), z(z), w(w) {}
	vec4(const float& x, const vec2& vec, const float& w) :x(x), y(vec.x), z(vec.y), w(w) {}
	vec4(const float& x, const float& y, const vec2& vec) :x(x), y(y), z(vec.x), w(vec.y) {}
	vec4(const vec3& vec) : x(vec.x), y(vec.y), z(vec.z), w(0) {}
	vec4(const vec3& vec, const float& w) : x(vec.x), y(vec.y), z(vec.z), w(w) {}
	vec4(const float& x, const vec3& vec) : x(x), y(vec.x), z(vec.y), w(vec.z) {}
#pragma endregion
#pragma region Math
  //Commonly Used Vectors Math Operation. More Details in "vec4.cpp" file.
	vec4& add(const vec4& add);
	vec4& add(const vec2& add);
	vec4& add(const vec3& add);
	vec4& subtract(const vec4& sub);
	vec4& subtract(const vec2& sub);
	vec4& subtract(const vec3& sub);
	vec4& multiply(const vec4& mult);
	vec4& multiply(const vec2& mult);
	vec4& multiply(const vec3& mult);
	vec4& divide(const vec4& div);
	vec4& divide(const vec2& div);
	vec4& divide(const vec3& div);
	vec4& multiply(const float& mult);
	vec4& divide(const float& div);
	vec4& multiply(const mat4& mult);
	inline vec2 XY()         const { return vec2(x, y); }
	inline vec2 YZ()         const { return vec2(y, z); }
	inline vec2 ZW()         const { return vec2(z, w); }
	inline vec3 XYZ()        const { return vec3(x, y, z); }
	inline vec3 YZW()        const { return vec3(y, z, w); }
	inline vec4 normalized() const { return *this / magnitude(); } //Vector Normalization. -> vector/vector.Length()
	inline float magnitude() const { return sqrtf(x*x + y*y + z*z + w*w); } //returns Vector Magnitude(Length).
	inline float sum()       const { return x + y + z + w; } //returns the sum of all the elements in the Vector.
	inline float abs_sum()   const { return fabsf(x) + fabsf(y) + fabsf(z) + fabsf(w); } //returns the sum of all the absolute values of the elements in the Vector.
	inline static float distance(const vec4& left, const vec4& right) { return (fabsf(left.x - right.x) + fabsf(left.y - right.y) + fabsf(left.z - right.z) + fabsf(left.w - right.w)); } //returns the Distance between two Vectors.
#pragma endregion
#pragma region Operators
  //Commonly used Vector´s Operators.
	friend vec4  operator+(vec4 left, const vec4& right) { return left.add(right); }
	friend vec4  operator+(vec4 left, const vec2& right) { return left.add(right); }
	friend vec4  operator+(vec4 left, const vec3& right) { return left.add(right); }
	friend vec4  operator-(vec4 left, const vec4& right) { return left.subtract(right); }
	friend vec4  operator-(vec4 left, const vec2& right) { return left.subtract(right); }
	friend vec4  operator-(vec4 left, const vec3& right) { return left.subtract(right); }
	friend vec4  operator*(vec4 left, const vec4& right) { return left.multiply(right); }
	friend vec4  operator*(vec4 left, const vec2& right) { return left.multiply(right); }
	friend vec4  operator*(vec4 left, const vec3& right) { return left.multiply(right); }
	friend vec4  operator/(vec4 left, const vec4& right) { return left.divide(right); }
	friend vec4  operator/(vec4 left, const vec2& right) { return left.divide(right); }
	friend vec4  operator/(vec4 left, const vec3& right) { return left.divide(right); }
	friend vec4  operator*(vec4 left, const float& right) { return left.multiply(right); }
	friend vec4  operator*(const float& left, vec4 right) { return right.multiply(left); }
	friend vec4  operator/(vec4 left, const float& right) { return left.divide(right); }
	friend vec4  operator/(const float& left, vec4 right) { return right.divide(left); }
	friend vec4  operator*(vec4 left, const mat4& right) { return left.multiply(right); }
	friend vec4  operator*(const mat4& left, vec4 right) { return right.multiply(left); }
	vec4& operator+=(const vec4& addto) { return add(addto); }
	vec4& operator+=(const vec2& addto) { return add(addto); }
	vec4& operator+=(const vec3& addto) { return add(addto); }
	vec4& operator-=(const vec4& sub) { return subtract(sub); }
	vec4& operator-=(const vec2& sub) { return subtract(sub); }
	vec4& operator-=(const vec3& sub) { return subtract(sub); }
	vec4& operator*=(const vec4& mult) { return multiply(mult); }
	vec4& operator*=(const vec2& mult) { return multiply(mult); }
	vec4& operator*=(const vec3& mult) { return multiply(mult); }
	vec4& operator/=(const vec4& div) { return divide(div); }
	vec4& operator/=(const vec2& div) { return divide(div); }
	vec4& operator/=(const vec3& div) { return divide(div); }
	vec4& operator*=(const float& mult) { return multiply(mult); }
	vec4& operator/=(const float& div) { return divide(div); }
	vec4& operator*=(const mat4& mat) { return multiply(mat); }
	bool operator==(const vec4& equalto)  const { return (x == equalto.x) && (y == equalto.y) && (z == equalto.z) && (w == equalto.w); } //Boolean Comparison of two Vectors equality. 
	bool operator!=(const vec4& notequal) const { return (x != notequal.x) || (y != notequal.y) || (z != notequal.z) || (w != notequal.w);/* !(*this == notequal) */ } //Boolean Comparison  of two Vectors inequality.
	friend std::ostream& operator<<(std::ostream& stream, const vec4& vec) { return stream << "vec4(" << vec.x << "," << vec.y << "," << vec.z << "," << vec.w << ")"; } //Used to Output Vector´s Elements with "ostream" class.
#pragma endregion
};
}
}

