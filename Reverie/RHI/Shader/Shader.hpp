#pragma once

#include "ShaderTypes.hpp"
#include "Math/Math.hpp"

#include <memory>
#include <vector>

namespace Reverie
{
  class Shader
  {    
  public:
    std::vector<Uniform> uniforms;

  public:
    virtual void SetMat4(const std::string& name, const Math::mat4& value) const = 0;

    virtual void Us()     = 0;
    virtual void Unbind() = 0;
    virtual void Delete() = 0;

    virtual void SetInt(const std::string& name, int value) const = 0;
    virtual void SetBool(const std::string& name, bool value) const = 0;
    virtual void SetFloat(const std::string& name, float value) const = 0;
    virtual void SetFloat2(const std::string& name, const Math::vec2<float>& value) const = 0;
    virtual void SetFloat3(const std::string& name, const Math::vec3<float>& value) const = 0;
    virtual void SetFloat4(const std::string& name, const Math::vec4<float>& value) const = 0;
  };
}