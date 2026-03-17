#pragma once
#include <vector>
#include <string.h>
#include "../utils/FileReader.h"
#include "../maths/vec3.h"
#include "OBJModel.h"
using GameEnginePrototype::maths::vec3;
namespace GameEnginePrototype {
 OBJModel* loadOBJFile(const char* file_path)
 {
	FileReader reader(file_path);
 	OBJModel* obj_model = new OBJModel();
	float maxx=0, maxy=0, maxz=0;
	float minx=0, miny=0, minz=0;
 	while (reader.nextLine())
 	{
		const char* line = reader.getLine();
 		if (!strncmp(line, "v ", 2))
 		{
 			vec3 vertex;
 			sscanf_s(line, "v %f %f %f", &vertex.x, &vertex.y, &vertex.z);
 			obj_model->vertices_positions.push_back(vertex.x);
 			obj_model->vertices_positions.push_back(vertex.y);
 			obj_model->vertices_positions.push_back(vertex.z);
			if (vertex.x > maxx) maxx = vertex.x;
			else if (vertex.x < minx) minx = vertex.x;
			if (vertex.y > maxy) maxy = vertex.y;
			else if (vertex.y < miny) miny = vertex.y;
			if (vertex.z > maxz) maxz = vertex.z;
			else if (vertex.z < minz) minz = vertex.z;
 		}
 		else if (!strncmp(line, "f ", 2))
 		{
 			unsigned int i1, i2, i3;
			if (sscanf_s(line, "f %u %u %u", &i1, &i2, &i3)==3);
			else if (sscanf_s(line, "f %u//%*u %u//%*u %u//%*u", &i1, &i2, &i3)==3);
 			obj_model->indices.push_back(i1 - 1);
 			obj_model->indices.push_back(i2 - 1);
 			obj_model->indices.push_back(i3 - 1);
 		}
 	}
	const float add_x = fdimf(maxx,minx) * 0.5f - maxx;
	const float add_y = fdimf(maxy,miny) * 0.5f - maxy;
	const float add_z = fdimf(maxz,minz) * 0.5f - maxz;
	const float inv_absmax = 1/fmaxf(fmaxf(fmaxf(fabs(maxx + add_x), fabs(minx + add_x)), fmaxf(fabs(maxy + add_y), fabs(miny + add_y))),
		                     fmaxf(fabs(maxz + add_z), fabs(minz + add_z)));
	for (unsigned int i = 0; i < obj_model->vertices_positions.size(); i+=3)
	{
	  obj_model->vertices_positions[i] += add_x;
	  obj_model->vertices_positions[i] *= inv_absmax;
	  obj_model->vertices_positions[i + 1] += add_y;
	  obj_model->vertices_positions[i + 1] *= inv_absmax;
	  obj_model->vertices_positions[i + 2] += add_z;
	  obj_model->vertices_positions[i + 2] *= inv_absmax;
	}
	if (!obj_model->vertices_normals.size())
	obj_model->calculateNormals();
 	return obj_model;
 }
}