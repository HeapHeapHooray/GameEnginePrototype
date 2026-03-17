#include "Bitmap.h"



Bitmap::Bitmap(const char* file_path)
{
	readBMP(file_path);
}

Bitmap::~Bitmap()
{
	delete[] bmpData;
}
void Bitmap::readBMP(const char* file_path)
{
	bmpData = (unsigned char*)FileReader::ReadFromTextFile(file_path);
	header_size = 40;// (*(int*)&bmpData[14]);
	width = (*(int*)&bmpData[18]);
	height = (*(int*)&bmpData[22]);
	std::cout << "Width: " << width << "Height: " << height << std::endl;
	size = 3*width*height;
	//for (unsigned int i = header_size; i < size; i += 3)
	//{
	//bmpData[i] += bmpData[i + 2];
	//bmpData[i + 2] = bmpData[i] - bmpData[i + 2];
	//bmpData[i] -= bmpData[i + 2];
	//}
}