#pragma once

#include "Vender/GL/glew.h"
#include "RHI/Texture.hpp"

namespace Reverie
{
  class GLTexture : public Texture
  {
  public:
    GLTexture(uint32_t w, uint32_t h, TextureFormat fmt);
    ~GLTexture() override;

    void Resize(uint32_t w, uint32_t h) override;

    void BindAsImage(uint32_t slot, TextureAccess access) override;
    void Bind(uint32_t slot) override;

    uint32_t GetWidth()  const override { return m_Width;  }
    uint32_t GetHeight() const override { return m_Height; }
    TextureID GetNativeHandle() const override;

  private:
    GLuint        m_Handle = 0;
    uint32_t      m_Width = 0, m_Height = 0;
    TextureFormat m_Format;
  };
}