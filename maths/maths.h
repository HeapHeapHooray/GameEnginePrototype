#pragma once
#define _USE_MATH_DEFINES
#include <math.h>
#include "vec2.h"
#include "vec3.h"
#include "vec4.h"
#include "Quaternion.h"
#include "mat4.h"
namespace GameEnginePrototype { namespace maths {
	inline float toRadians(const float& degrees)
	{
	  return (float)(degrees * (M_PI / 180));
	}

	inline float toDegrees(const float& radians)
	{
	  return (float)(radians * (180 / M_PI));
	}
}
}