#include "GLComputeShader.hpp"

namespace Reverie
{
  GLComputeShader::GLComputeShader(const char* path)
  {
    std::ifstream file(path);
    std::stringstream ss;
    ss << file.rdbuf();
    std::string src = ss.str();
  
    GLuint shader = glCreateShader(GL_COMPUTE_SHADER);
    const char* cstr = src.c_str();
  
    glShaderSource(shader, 1, &cstr, nullptr);
    glCompileShader(shader);
  
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  
    if (!success)
    {
      GLint len;
      glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
      std::string log(len, ' ');
      glGetShaderInfoLog(shader, len, &len, log.data());
      std::cout << "Compute shader error:\n" << log << "\n";
    }
  
    m_Program = glCreateProgram();
    glAttachShader(m_Program, shader);
    glLinkProgram(m_Program);
  
    glGetProgramiv(m_Program, GL_LINK_STATUS, &success);
    if (!success)
    {
      GLint len;
      glGetProgramiv(m_Program, GL_INFO_LOG_LENGTH, &len);
      std::string log(len, ' ');
      glGetProgramInfoLog(m_Program, len, &len, log.data());
      std::cout << "Link error:\n" << log << "\n";
    }
  
    glDeleteShader(shader);
  }

  GLComputeShader::~GLComputeShader() { glDeleteProgram(m_Program); }

  void GLComputeShader::Bind()   { glUseProgram(m_Program); }
  void GLComputeShader::Unbind() { glUseProgram(0); }

  void GLComputeShader::Dispatch(uint32_t x, uint32_t y, uint32_t z)
  {
    glDispatchCompute(x, y, z);
  }

  void GLComputeShader::MemoryBarrier()
  {
    glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT |
                    GL_SHADER_STORAGE_BARRIER_BIT);
  }

  void GLComputeShader::SetInt    (const char* name, int v)                      { glUniform1i (Loc(name), v);                        }
  void GLComputeShader::SetFloat  (const char* name, float v)                    { glUniform1f (Loc(name), v);                        }
  void GLComputeShader::SetFloat3 (const char* name, const Math::vec3<float>& v) { glUniform3fv(Loc(name), 1, &v.x);                  }
  void GLComputeShader::SetFloat4 (const char* name, const Math::vec4<float>& v) { glUniform4fv(Loc(name), 1, &v.x);                  }
  void GLComputeShader::SetMat4   (const char* name, const Math::mat4& m)        { glUniformMatrix4fv(Loc(name), 1, GL_FALSE, &m[0]); }

  GLint GLComputeShader::Loc(const char* name)                                   { return glGetUniformLocation(m_Program, name);      }
}