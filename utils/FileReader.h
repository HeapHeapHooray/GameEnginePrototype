#pragma once
#include <iostream>
namespace GameEnginePrototype {
 class FileReader
 {
 private:
 	FILE* m_file;
 	char* last_line;
	unsigned long file_size;
 public:
 	FileReader(const char* file_path);
 	~FileReader();
 	bool nextLine();
 	inline const char* getLine() { return last_line; }
 	static char* ReadFromTextFile(const char* file_path);
 };
}

