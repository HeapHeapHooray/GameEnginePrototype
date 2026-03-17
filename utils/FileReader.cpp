#include "../utils/FileReader.h"
namespace GameEnginePrototype {
FileReader::FileReader(const char* file_path)
{
	fopen_s(&m_file, file_path, "rb");
	fseek(m_file, 0, SEEK_END);
	file_size = ftell(m_file);
	rewind(m_file);
}
FileReader::~FileReader()
{
	fclose(m_file);
	delete[] last_line;
}
bool FileReader::nextLine()
{
	if (feof(m_file)) return false;
	delete[] last_line;
	const unsigned int remainingSize = file_size - ftell(m_file);
	last_line = new char[remainingSize];
	if (remainingSize<2||fgets(last_line,remainingSize, m_file) == NULL) return false;
	return true;
}
char* FileReader::ReadFromTextFile(const char* file_path)
{
	FILE* file;
	char* buffer;
	fopen_s(&file, file_path, "rb");
	fseek(file, 0, SEEK_END);
	unsigned long size = ftell(file);
	buffer = new char[size + 1];
	memset(buffer, 0, size + 1);
	rewind(file);
	fread_s(buffer, sizeof(char)*size, 1, size, file);
	return buffer;
}
}