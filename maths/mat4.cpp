#include "mat4.h"
namespace GameEnginePrototype { namespace maths {
#pragma region Constructors
  //Constructors used by Matrix4 class instancing.
	mat4::mat4() //Default Matrix4´s Constructor. 
	{
		memset(elements, 0,16*sizeof(float));
	}
	mat4::mat4(const vec4& row0, const vec4& row1, const vec4& row2, const vec4& row3)
	{
		rows[0] = row0;
		rows[1] = row1;
		rows[2] = row2;
		rows[3] = row3;
	}
	mat4::mat4(const float& diagonal) //Creates a Diagonal Matrix using "diagonal" float.
	{
		for (unsigned char i = 0; i < 15; i++)
			elements[i] = (i % 5 == 0) ? diagonal : 0;
		elements[15] = 1;
	}
	mat4::mat4(const vec3& diagonal) //Creates a Diagonal Matrix using "diagonal" vec3 (identical to the Scale Matrix).
	{
		memset(elements, 0, 15 * sizeof(float));
		elements[0]  = diagonal.x;
		elements[5]  = diagonal.y;
		elements[10] = diagonal.z;
		elements[15] = 1;
	}
	mat4::mat4(const vec4& diagonal) //Creates a Diagonal Matrix using "diagonal" vec4.
	{
		memset(elements, 0, 15 * sizeof(float));
		elements[0]  = diagonal.x;
		elements[5]  = diagonal.y;
		elements[10] = diagonal.z;
		elements[15] = diagonal.w;
	}
#pragma endregion
#pragma region Math
  //Math Functions and Operations Used by Matrix4 Class.
	mat4& mat4::multiply(const mat4& mult) //Matrix4 Multiplication. NOTE: Consider Optmizing it, like replacing (i*4 and i++) by (i and i+=4). - DONE!
	{
		float data[16];
		for (unsigned char i = 0; i < 16; i += 4)
			for (unsigned char y = 0; y < 4; y++)
			{
				float sum = 0;
				for (unsigned char e = 0; e < 4; e++)
					sum += elements[e + i] * mult.elements[y + e * 4];
				data[y + i] = sum;
			}
		memcpy(elements, data, 16 * sizeof(float));
		return *this;
	}

	mat4& mat4::multiply(const float& mult)
	{
		for (unsigned char i = 0; i < 16; i++)
			elements[i] *= mult;
		return *this;
	}
	mat4& mat4::add(const mat4& add)
	{
		for (unsigned char i = 0; i < 16; i++)
			elements[i] += add.elements[i];
		return *this;
	}
	mat4& mat4::subtract(const mat4& sub)
	{
		for (unsigned char i = 0; i < 16; i++)
			elements[i] -= sub.elements[i];
		return *this;
	}
#pragma region Static
	mat4 mat4::translation(const float& translation) //returns a Simple Translation Matrix.
	{
		mat4 return_(1.0f);
		return_.elements[3]  = translation;
		return_.elements[7]  = translation;
		return_.elements[11] = -translation;
		return return_;
	}
	mat4 mat4::translation(const vec3& translation) //returns a Simple Translation Matrix.
	{
		mat4 return_(1.0f);
		return_.elements[3]  = translation.x;
		return_.elements[7]  = translation.y;
		return_.elements[11] = -translation.z;
		return return_;
	}
	mat4 mat4::rotation(const vec3& axis, const float& angle) //returns a Rotation Matrix. NOTE: Consider Optimizing it.
	{
		mat4 return_;
		const float angle_in_radians = toRadians(angle),
			s = sinf(angle_in_radians),
			c = cosf(angle_in_radians),
			omc = 1 - c,
			xyomc = axis.x*axis.y*omc,
			xzomc = axis.x*axis.z*omc,
			yzomc = axis.y*axis.z*omc;
		return_.elements[0] = c + axis.x * axis.x * omc;
		return_.elements[1] = xyomc - axis.z * s;
		return_.elements[2] = xzomc + axis.y * s;
		return_.elements[4] = xyomc + axis.z * s;
		return_.elements[5] = c + axis.y * axis.y * omc;
		return_.elements[6] = yzomc - axis.x * s;
		return_.elements[8] = xzomc - axis.y * s;
		return_.elements[9] = yzomc + axis.x * s;
		return_.elements[10] = c + axis.z * axis.z * omc;
		return_.elements[15] = 1;

		return return_;
	}
	mat4 mat4::orthographic(const float& left, const float& right, const float& bottom, const float& top, const float& near, const float& far) //returns a Orthographic Matrix (a Projection Matrix that doesn´t performs changes in perspective division depending on distance from Origin).
	{
		mat4 return_;
const float rml = right - left,
		    tmb = top - bottom,
		    fmn = far - near;
		return_.elements[0] = 2 / rml;
		return_.elements[3] = -(right + left) / rml;
		return_.elements[5] = 2 / tmb;
		return_.elements[7] = -(top + bottom) / tmb;
		return_.elements[10] = -2 / fmn;
		return_.elements[11] = (far + near) / fmn;
		return_.elements[15] = 1;
		return return_;
	}
	mat4 mat4::orthographic(const float& right,const float& top, const float& near, const float& far) //returns a Orthographic Matrix (a Projection Matrix that doesn´t performs changes in perspective division depending on distance from Origin).
	{
		mat4 return_;
		const float fmn = far - near;
		return_.elements[0] = 1/right;
		return_.elements[5] = 1/top;
		return_.elements[10] = -2 / fmn;
		return_.elements[11] = (far + near) / fmn;
		return_.elements[15] = 1;
		return return_;
	}
	mat4 mat4::perspective(const float& left, const float& right, const float& bottom, const float& top, const float& near, const float& far) //returns a Perspective Matrix(a Projection Matrix that performs changes in perspective division to create a three-dimensional effect).
	{
		mat4 return_;
const float rml = right - left,
		    tmb = top - bottom,
		    nmf = near-far,
            near_times_2 = near * 2;
		return_.elements[0] = near_times_2 / rml;
		return_.elements[2] = (right + left) / rml;
		return_.elements[5] = near_times_2 / tmb;
		return_.elements[6] = (top + bottom) / tmb;
		return_.elements[10] = (far + near) / nmf;
		return_.elements[11] = -(near_times_2 * far) / nmf;
		return_.elements[14] = 1;
		return return_;
	}
	mat4 mat4::perspective(const float& FOV, const float& aspect_ratio, const float& near, const float& far) //returns a Perspective Matrix using FOV(Field of View) and Aspect Ratio.
	{
		mat4 return_;
const float tan_half_FOV = tanf(toRadians(FOV / 2)),
			near_minus_far = near-far;

		return_.elements[0] = 1 / (aspect_ratio * tan_half_FOV);
		return_.elements[5] = 1 / tan_half_FOV;
		return_.elements[10] = (near+far) / near_minus_far;
		return_.elements[11] = (2*far * near) / near_minus_far;
		return_.elements[14] = -1;
		return return_;
	}
#pragma endregion
#pragma endregion 
#pragma region Operators
		//Commonly used Matrix4 Operators.
		std::ostream& operator<<(std::ostream& stream, const mat4& mat)
		{
			stream << "mat4" << std::endl << "(";
			for (unsigned char i = 0; i < 16; i += 4) //NOTE: Consider Optimizing this setting to the stream 4 elements per loop. (i+=4). - DONE BUT NEEDS TO BE RECONSIDERATED.
			{
				stream << mat.elements[i] << "," << mat.elements[i + 1] << "," << mat.elements[i + 2] << "," << mat.elements[i + 3];
				if (i >= 12)
					break;
				stream << "," << std::endl;
			}
			return stream << ")";
		}
#pragma endregion
}
}