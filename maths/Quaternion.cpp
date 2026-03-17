#include "Quaternion.h"
namespace GameEnginePrototype { namespace maths {
  #define TOLERANCE 0.00001f //Constant Used by "Normalize" function to determine Quaternion´s proximity to a Unit Length Quaternion (Normalized Quaternion).
#pragma region Math
   Quaternion Quaternion::Multiply(const Quaternion& quat) const //Quaternions Multiply Function.
   {
   	return Quaternion(w * quat.x + x * quat.w + y * quat.z - z * quat.y,
   		              w * quat.y + y * quat.w + z * quat.x - x * quat.z,
   		              w * quat.z + z * quat.w + x * quat.y - y * quat.x,
   		              w * quat.w - x * quat.x - y * quat.y - z * quat.z);
   }
   Quaternion& Quaternion::Normalize() //Quaternion Normalization. -> quaternion/Quaternion.Length()
   {
   	float mag = Magnitude();
   	if (mag > TOLERANCE && fabs(mag - 1.0f) > TOLERANCE)
   	{
   		x /= mag;
   		y /= mag;
   		z /= mag;
   		w /= mag;
   	}
   	return *this;
   }

   vec4 Quaternion::toAxis() const
   {
   	float radians_by_two = acosf(w);
	float rad_by_two_sin = sinf(radians_by_two);
   	if (radians_by_two*rad_by_two_sin == 0)
   		return XYZW();
   	return vec4(x / rad_by_two_sin, y / rad_by_two_sin, z / rad_by_two_sin, toDegrees(radians_by_two * 2));
   }
   Quaternion& Quaternion::fromAxis(const vec3& axis, const float& angle) //returns Quaternion created By Certain Axis and Angle.
   {
   	float radians_by_two = toRadians(angle) / 2, rad_by_two_sin = sinf(radians_by_two);
   	x = rad_by_two_sin * axis.x;
   	y = rad_by_two_sin * axis.y;
   	z = rad_by_two_sin * axis.z;
   	w = cosf(radians_by_two);
   	return *this;
   }
   mat4 Quaternion::toMatrix() const
   {
   	float x2 = 2 * x, y2 = 2 * y, z2 = 2 * z, xx, yy, zz, xy, xz, yz, wx, wy, wz;
   	xx = x*x2;
   	yy = y*y2;
   	zz = z*z2;
   	xy = x*y2;
   	xz = x*z2;
   	yz = y*z2;
   	wx = w*x2;
   	wy = w*y2;
   	wz = w*z2;
   	return mat4(vec4(1.0f - (yy - zz), (xy - wz), (xz + wy), 0.0f),
   		        vec4((xy + wz), 1.0f - (xx + zz), (yz - wx), 0.0f),
   		        vec4((xz - wy), (yz + wx), 1.0f - (xx + yy), 0.0f),
   		        vec4(0.0f, 0.0f, 0.0f, 1.0f));
   }
 vec2 Quaternion::Rotate(const vec2& vec) const //returns a Quaternion that is the rotation of vec by current Quaternion. (vec2)
   {
 const float vec_m_conjx =  vec.x*w - vec.y*z,
		     vec_m_conjy =  vec.y*w + vec.x*z,
		     vec_m_conjz = -vec.x*y + vec.y*x,
		     vec_m_conjw =  vec.x*x + vec.y*y; //Equivalent to Quaternion(vec).Multiply(Conjugate());
   return vec2(w*vec_m_conjx + x*vec_m_conjw + y*vec_m_conjz - z*vec_m_conjy,
		       w*vec_m_conjy + y*vec_m_conjw + z*vec_m_conjx - x*vec_m_conjz); //Equivalent to Multiply(Quaternion(vec).Multiply(Conjugate()));
   }
 vec3 Quaternion::Rotate(const vec3& vec) const //returns a Quaternion that is the rotation of vec by current Quaternion. (vec3)
   {
 const float vec_m_conjx = vec.x*w - vec.y*z + vec.z*y,
		     vec_m_conjy = vec.y*w - vec.z*x + vec.x*z,
		     vec_m_conjz = vec.z*w - vec.x*y + vec.y*x,
		     vec_m_conjw = vec.x*x + vec.y*y + vec.z*z; //Equivalent to Quaternion(vec).Multiply(Conjugate());
   return vec3(w*vec_m_conjx + x*vec_m_conjw + y*vec_m_conjz - z*vec_m_conjy,
	           w*vec_m_conjy + y*vec_m_conjw + z*vec_m_conjx - x*vec_m_conjz,
	           w*vec_m_conjz + z*vec_m_conjw + x*vec_m_conjy - y*vec_m_conjx); //Equivalent to Multiply(Quaternion(vec).Multiply(Conjugate()));
   }
#pragma endregion
}
}