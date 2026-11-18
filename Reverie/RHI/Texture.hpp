#pragma once

#include <stdint.h>
#include <cstddef>

//same as the data type used by imTextureID;
typedef unsigned long long TextureID;

namespace Reverie
{
  enum class TextureAccess { ReadOnly, WriteOnly, ReadWrite };
  enum class TextureFormat { RGBA8, BGRA8, RGBA16F, RGBA32F, Depth32 };

  // texture2D maybe
  class Texture
  {
  public:
    virtual ~Texture() = default;

    virtual void Resize(uint32_t width, uint32_t height) = 0;
    virtual void BindAsImage(uint32_t slot, TextureAccess access) = 0;
    virtual void Bind(uint32_t slot) = 0;

    virtual uint32_t GetWidth() const = 0;
    virtual uint32_t GetHeight() const = 0;
    virtual TextureID GetNativeHandle() const = 0; // GLuint or VkImageView etc.
  };
}