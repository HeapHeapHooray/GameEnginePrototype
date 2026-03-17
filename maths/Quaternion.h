#pragma once
#include <maths.h>
namespace GameEnginePrototype { namespace maths {
struct Quaternion
{
  //TODO: "Finish",Optimize and Organize Quaternion Class. - DONE BUT NEEDS TO BE RECONSIDERATED AFTER FUTURE IMPLEMENTATIONS.
  //TODO: IF REQUIRED Change Math Functions to return a Quaternion pointer to the Creation of Operators.
  float x, y, z, w; //Quaternion큦 Elements.
#pragma region Constructors
  //Constructors Used by Quaternion Class Instancing.
    Quaternion() :x(0), y(0), z(0), w(0) {}
    Quaternion(const float& x, const float& y, const float& z, const float& w) :x(x), y(y), z(z), w(w) {}
    Quaternion(const vec3& vec) :x(vec.x), y(vec.y), z(vec.z), w(0) {}
    Quaternion(const vec3& vec, const float& w) :x(vec.x), y(vec.y), z(vec.z), w(w) {}
    Quaternion(const vec4& vec) :x(vec.x), y(vec.y), z(vec.z), w(vec.w) {}
    Quaternion(const vec2& xy, const vec2& zw) :x(xy.x), y(xy.y), z(zw.x), w(zw.y) {}
#pragma endregion
#pragma region Math
  //Math Operations Used By Quaternion Class. More Details in "Quaternion.cpp" file.
	Quaternion Multiply(const Quaternion& quat)    const;
	inline	Quaternion Multiply(const float& mult) const { return Quaternion(x*mult, y*mult, z*mult, w*mult); } //Simple Quaternion by Scalar Multiply Operation.
	inline  Quaternion Divide(const float& div)    const { return (div != 0) ? Quaternion(x / div, y / div, z / div, w / div) : *this; } //Simple Quaternion by Scalar Divide Operation.
	inline	Quaternion Add(const Quaternion& add)  const { return Quaternion(x + add.x, y + add.y, z + add.z, w + add.w); } //Simple Quaternion Addition Math Operation.
	inline	Quaternion Sub(const Quaternion& sub)  const { return Quaternion(x - sub.x, y - sub.y, z - sub.z, w - sub.w); } //Simple Quaternion Subtraction Math Operation.
	inline	Quaternion Conjugate()                 const { return Quaternion(-x, -y, -z, w); } //returns Quaternions큦 Conjugate(a Conjugate(or inverse Rotation) Represents a World->Local rotation).      
	inline  vec3 XYZ()                             const { return vec3(x, y, z); } //returns a vec3 with Quaternion큦 x,y,z Elements.
	inline  vec4 XYZW()                            const { return vec4(x, y, z, w); }
	inline  float Magnitude()                      const { return sqrtf(x*x + y*y + z*z + w*w); } //returns Quaternion큦 Magnitude(Length).
	vec4 toAxis()                                  const;
	mat4 toMatrix()                                const;
	vec2 Rotate(const vec2& vec)             const;
	vec3 Rotate(const vec3& vec)             const;
	Quaternion& Normalize();
	Quaternion& fromAxis(const vec3& axis, const float& angle);
	inline  static Quaternion Identity() { return Quaternion(0, 0, 0, 1); } //returns a Identity Quaternion. 
#pragma endregion
#pragma region Operators
  //Commonly Used Quaternion큦 Operators.
	inline Quaternion operator*(const Quaternion& quat) const { return Multiply(quat); }
	inline Quaternion operator*(const float& mult)      const { return Multiply(mult); }
	inline Quaternion operator/(const float& div)       const { return Divide(div); }
	inline Quaternion operator+(const Quaternion& add)  const { return Add(add); }
	inline Quaternion operator-(const Quaternion& sub)  const { return Sub(sub); }
	bool operator==(const Quaternion& equalto)          const { return (x == equalto.x) && (y == equalto.y) && (z == equalto.z) && (w == equalto.w); } //Boolean Comparison of two Quaternions equality. 
	bool operator!=(const Quaternion& notequal)         const {
		return (x != notequal.x) || (y != notequal.y) || (z != notequal.z) ||
			(w != notequal.w); /* !(*this == notequal) */
	} //Boolean Comparison of two Quaternions inequality. 
	friend std::ostream& operator<<(std::ostream& stream, const Quaternion& quat) {
		return stream << "Quaternion(" << quat.x << "," <<
			quat.y << "," << quat.z << "," << quat.w << ")";
	} //Used to Output Vector큦 Elements with "ostream" class.
#pragma endregion
};
}
}
