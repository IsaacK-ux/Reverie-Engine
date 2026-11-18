#include "GLTexture.hpp"

namespace Reverie
{
  GLTexture::GLTexture(uint32_t w, uint32_t h, TextureFormat fmt)
  {
    m_Format = fmt;
    Resize(w, h);
  }

  GLTexture::~GLTexture() { if (m_Handle) glDeleteTextures(1, &m_Handle); }

  void GLTexture::Resize(uint32_t w, uint32_t h)
  {
    if (m_Handle) glDeleteTextures(1, &m_Handle);
    m_Width = w; m_Height = h;

    GLenum internalFmt = (m_Format == TextureFormat::RGBA32F) ? GL_RGBA32F : GL_RGBA8;
    glGenTextures(1, &m_Handle);
    glBindTexture(GL_TEXTURE_2D, m_Handle);
    glTexImage2D(GL_TEXTURE_2D, 0, internalFmt, w, h, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  }

  void GLTexture::BindAsImage(uint32_t slot, TextureAccess access)
  {
    GLenum glAccess;
    switch (access) {
      case TextureAccess::ReadOnly:  glAccess = GL_READ_ONLY;  break;
      case TextureAccess::WriteOnly: glAccess = GL_WRITE_ONLY; break;
      default:                       glAccess = GL_READ_WRITE; break;
    }
    GLenum fmt = (m_Format == TextureFormat::RGBA32F) ? GL_RGBA32F : GL_RGBA8;
    glBindImageTexture(slot, m_Handle, 0, GL_FALSE, 0, glAccess, fmt);
  }

  void GLTexture::Bind(uint32_t slot)
  {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_Handle);
  }

  TextureID GLTexture::GetNativeHandle() const
  {
    return (TextureID)m_Handle;
  }
}