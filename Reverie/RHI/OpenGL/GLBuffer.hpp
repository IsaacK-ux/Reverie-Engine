#pragma once

#include "RHI/Buffer.hpp"

namespace Reverie
{
   class GLBuffer : public Buffer
  {
  public:
    GLBuffer(size_t size, BufferUsage usage);
    ~GLBuffer() override;

    void Upload(const void* data, size_t size) override;
    void Bind(uint32_t slot) override;
    void Unbind() override;

  private:
    unsigned int m_Handle = 0;
  };
}