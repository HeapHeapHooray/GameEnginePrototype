#pragma once
#include <gl\glew.h>
#include <string>
namespace GameEnginePrototype { namespace graphics {
class Shader
{
//TODO: Error handling in Shader Creation.
unsigned short handler; //Shader Program´s Handler
public:
#pragma region Constructors
  //Constructors used by Shader class instancing.
  Shader(const GLchar* vs_source, const GLchar* fs_source);
  ~Shader();
#pragma endregion
#pragma region Binding
  void bind() const;
  inline void unbind() const;
  #pragma endregion
  inline const unsigned short& getProgramID() const { return handler; }
  inline const unsigned char getAttribID(const std::string& attribute_name) const { return glGetAttribLocation(handler, &attribute_name[0]); }
  inline const unsigned int getUniformID(const std::string& uniform_name) const { return glGetUniformLocation(handler, &uniform_name[0]); }
  static Shader* CreateFromFile(const char* vs_file_path, const char* fs_file_path);
};
}
}

