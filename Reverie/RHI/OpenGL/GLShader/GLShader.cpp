#include "Vender/GL/glew.h"
#include "GLShader.hpp"

namespace Reverie
{
  GLShader::GLShader(const char* VertexShaderPath, const char* FragmentShaderPath)
  {
    Init(VertexShaderPath, FragmentShaderPath);
  }

  void GLShader::Init(const char* VertexShaderPath, const char* FragmentShaderPath)
  {
    std::string VertexShadercode = ReadFile(VertexShaderPath);
    std::string FragmentShaderCode = ReadFile(FragmentShaderPath);

    const char* VertexShaderSource = VertexShadercode.c_str();
    const char* FragmentShaderSource = FragmentShaderCode.c_str();

    unsigned int VertexShader;
    unsigned int FragmentShader;
    char infoLog[512];
    int success;

    VertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(VertexShader, 1, &VertexShaderSource, NULL);
    glCompileShader(VertexShader);

    glGetShaderiv(VertexShader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
      glGetShaderInfoLog(VertexShader, 512, NULL, infoLog);
      std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << "\n";
      return;
    }

    FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FragmentShader, 1, &FragmentShaderSource, NULL);
    glCompileShader(FragmentShader);

    glGetShaderiv(FragmentShader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
      glGetShaderInfoLog(FragmentShader, 512, NULL, infoLog);
      std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << "\n";
      return;
    }

    ID = glCreateProgram();
    glAttachShader(ID, VertexShader);
    glAttachShader(ID, FragmentShader);
    glLinkProgram(ID);

    glGetProgramiv(ID, GL_LINK_STATUS, &success);
    if(!success)
    {
      glGetProgramInfoLog(ID, 512, NULL, infoLog);
      std::cout << "ERROR::SHADER::PROGRAM::COMPILATION_FAILED\n" << infoLog << "\n";
      return;
    }

    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);

    int nrUniforms;
    glGetProgramiv(ID, GL_ACTIVE_UNIFORMS, &nrUniforms);

    uniforms.resize(nrUniforms);

    char buffer[128];
    for (int i = 0; i < nrUniforms; ++i)
    {
      unsigned int glType;
      glGetActiveUniform(ID, i, sizeof(buffer), 0, &uniforms[i].size, &glType, buffer);

      uniforms[i].name = std::string(buffer);
      uniforms[i].type = SHADER_TYPE_BOOL;
      uniforms[i].location = glGetUniformLocation(ID, buffer);
    }
  }

  std::string GLShader::ReadFile(const char* shaderPath)
  {
    std::string code;
    std::fstream file;
    std::stringstream stream;

    file.exceptions(std::fstream::badbit | std::fstream::failbit);

    try
    {
      file.open(shaderPath);
      
      stream << file.rdbuf();

      code = stream.str();
    }
    catch(const std::exception& e)
    {
      std::cerr << e.what() << "\n";
    }
    
    return code;
  }

  void GLShader::Us() { glUseProgram(ID); }

  void GLShader::Unbind() { glUseProgram(0); }

  void GLShader::Delete() { glDeleteProgram(ID); }

  int GLShader::GetUniformLocation(const std::string& name) const
  {
    for (unsigned int i = 0; i < uniforms.size(); ++i)
    {
      if (uniforms[i].name == name)
        return uniforms[i].location;
    }
    return -1;
  }

  void GLShader::SetMat4(const std::string& name, const Math::mat4& value) const
  {
    int location = GetUniformLocation(name);
    if (location >= 0) glUniformMatrix4fv(location, 1, GL_FALSE, &value[0]);
  }

  void GLShader::SetInt(const std::string& name, int value) const 
  {
    int location = GetUniformLocation(name);
    if (location >= 0) glUniform1i(location, value);
  }

  void GLShader::SetFloat(const std::string& name, float value) const
  {
    int location = GetUniformLocation(name);
    if (location >= 0) glUniform1f(location, value);
  }

  void GLShader::SetFloat2(const std::string& name, const Math::vec2<float>& value) const
  {
    int location = GetUniformLocation(name);
    if (location >= 0) glUniform2f(location, value.x, value.y);
  }

  void GLShader::SetFloat3(const std::string& name, const Math::vec3<float>& value) const
  {
    int location = GetUniformLocation(name);
    if (location >= 0) glUniform3f(location, value.x, value.y, value.z);
  }

  void GLShader::SetFloat4(const std::string& name, const Math::vec4<float>& value) const
  {
    int location = GetUniformLocation(name);
    if (location >= 0) glUniform4f(location, value.x, value.y, value.z, value.w);
  }

  void GLShader::SetBool(const std::string& name, bool value) const
  {
    int location = GetUniformLocation(name);
    if (location >= 0) glUniform1i(location, value ? 1 : 0);
  }
}