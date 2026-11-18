#pragma once

#include <stdint.h>
#include <cstddef>

namespace Reverie
{
  enum class BufferUsage { Static, Dynamic, Stream };

  class Buffer
  {
  public:
    virtual ~Buffer() = default;
    virtual void Upload(const void* data, size_t size) = 0;
    virtual void Bind(uint32_t slot) = 0;
    virtual void Unbind() = 0;
  };
}