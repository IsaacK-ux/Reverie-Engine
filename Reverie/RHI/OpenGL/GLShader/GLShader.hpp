#pragma once

#include "RHI/Shader/Shader.hpp"

#include <fstream>
#include <sstream>
#include <iostream>

namespace Reverie
{
  class GLShader : public Shader
  {
    private:
      unsigned int ID;

      void Init(const char* VertexShaderPath, const char* FragmentShaderPath);
      std::string ReadFile(const char* shaderPath);

    public:
      GLShader(const char* VertexShaderPath, const char* FragmentShaderPath);
      void Us() override;
      void Unbind() override;
      void Delete() override;

      void SetInt(const std::string& name, int value) const override;
      void SetFloat(const std::string& name, float value) const override;
      void SetFloat2(const std::string& name, const Math::vec2<float>& value) const override;
      void SetFloat3(const std::string& name, const Math::vec3<float>& value) const override;
      void SetFloat4(const std::string& name, const Math::vec4<float>& value) const override;
      void SetBool(const std::string& name, bool value) const override;

      void SetMat4(const std::string& name, const Math::mat4& value)  const override;
      int GetUniformLocation(const std::string& name) const;
  };
}