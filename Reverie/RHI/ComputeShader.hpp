#pragma once

#include "Math/Math.hpp"
#include <stdint.h>

namespace Reverie
{
  class ComputeShader
  {
  private:

  public:
    virtual ~ComputeShader() = default;

    virtual void Bind()   = 0;
    virtual void Unbind() = 0;
    virtual void Dispatch(uint32_t x, uint32_t y, uint32_t z)              = 0;
    virtual void MemoryBarrier()                                           = 0;

    virtual void SetInt    (const char* name, int value)                     = 0;
    virtual void SetFloat  (const char* name, float value)                   = 0;
    virtual void SetFloat3 (const char* name, const Math::vec3<float>& v)    = 0;
    virtual void SetFloat4 (const char* name, const Math::vec4<float>& v)    = 0;
    virtual void SetMat4   (const char* name, const Math::mat4& m)           = 0;
  };
}