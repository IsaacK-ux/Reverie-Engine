#pragma once

#include "Math/vec4.hpp"
#include <stdint.h>

namespace Reverie
{
  class RenderCommand
  {
  public:
    virtual void Clear() = 0;
    virtual void SetClearColor(const Math::vec4<float> color) = 0;
    virtual void Resize(uint32_t width, uint32_t height) = 0;
  };
}