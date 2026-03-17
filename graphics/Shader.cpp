#include "Shader.h"
#include <iostream>
#include <vector>
#include "../utils/FileReader.h"
namespace GameEnginePrototype { namespace graphics {
#pragma region Constructors
//Constructors used by Shader class instancing.
Shader::Shader(const GLchar* vs_source, const GLchar* fs_source)
{
	unsigned int vs_handler, fs_handler;
	vs_handler = glCreateShader(GL_VERTEX_SHADER);
	fs_handler = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(vs_handler, 1, &vs_source, 0);
	glShaderSource(fs_handler, 1, &fs_source, 0);
	glCompileShader(vs_handler);
	glCompileShader(fs_handler);
	GLint success;
	glGetShaderiv(vs_handler, GL_COMPILE_STATUS, &success);
	std::cout << success << std::endl;
	glGetShaderiv(fs_handler, GL_COMPILE_STATUS, &success);
	std::cout << success << std::endl;
	GLint maxLength = 0;
	glGetShaderiv(vs_handler, GL_INFO_LOG_LENGTH, &maxLength);

	// The maxLength includes the NULL character
	std::vector<GLchar> errorLog(maxLength);
	glGetShaderInfoLog(vs_handler, maxLength, &maxLength, &errorLog[0]);
	for (GLchar character : errorLog)
		std::cout << character;
	handler = glCreateProgram();
	glAttachShader(handler, vs_handler);
	glAttachShader(handler, fs_handler);
	glDeleteShader(vs_handler);
	glDeleteShader(fs_handler);
	glLinkProgram(handler);
}

Shader::~Shader()
{
	glUseProgram(0);
	glDeleteProgram(handler);
}
#pragma endregion
#pragma region Binding
void Shader::bind() const
{
	glUseProgram(handler);
}

inline void Shader::unbind() const
{
	glUseProgram(0);
}
#pragma endregion
Shader* Shader::CreateFromFile(const char* vs_file_path, const char* fs_file_path)
{
	return new Shader(&FileReader::ReadFromTextFile(vs_file_path)[0], &FileReader::ReadFromTextFile(fs_file_path)[0]);
}
}
}