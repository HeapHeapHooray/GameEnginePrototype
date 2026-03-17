#pragma once
#include <iostream>
#include "utils\FileReader.h"
using namespace GameEnginePrototype;
class Bitmap
{
private:
	unsigned char* bmpData;
	unsigned int width, height;
	unsigned int header_size,size;
	void readBMP(const char* file_path);
public:
	Bitmap(const char* file_path);
	~Bitmap();
	const unsigned char* getData() { return bmpData + header_size; }
	const unsigned int& getDataSize() { return size; }
	const unsigned int& getWidth() { return width; }
	const unsigned int& getHeight() { return height; }
	const unsigned int& getHeaderSize() { return header_size; }
};

