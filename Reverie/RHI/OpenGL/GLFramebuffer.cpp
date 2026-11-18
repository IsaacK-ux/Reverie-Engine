#include "GLFramebuffer.hpp"
#include "Vender/GL/glew.h"

namespace Reverie
{
  GLFramebuffer::GLFramebuffer(uint32_t width, uint32_t height)
  : m_width(width), m_height(height)
  {
    Invalidate(width, height);
  }

  GLFramebuffer::~GLFramebuffer()
  {
    glDeleteFramebuffers(1,  &m_RendererID);
    glDeleteTextures(1,      &m_colorAttachment);
    glDeleteRenderbuffers(1, &m_depthAttachment);
  }

  void GLFramebuffer::Invalidate(uint32_t width, uint32_t height)
  {
    if (m_RendererID)
    {
      glDeleteFramebuffers(1,  &m_RendererID);
      glDeleteTextures(1,      &m_colorAttachment);
      glDeleteRenderbuffers(1, &m_depthAttachment);
    }

    glGenFramebuffers(1, &m_RendererID);
    glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);

    glGenTextures(1, &m_colorAttachment);
    glBindTexture(GL_TEXTURE_2D, m_colorAttachment);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_colorAttachment, 0);

    glGenRenderbuffers(1, &m_depthAttachment);
    glBindRenderbuffer(GL_RENDERBUFFER, m_depthAttachment);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_depthAttachment);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
  }

  void GLFramebuffer::Bind()
  {
    glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);
  }

  void GLFramebuffer::Unbind()
  {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
  }

  void GLFramebuffer::Resize(uint32_t width, uint32_t height)
  {
    if (width == 0 || height == 0) return;
    if (width == m_width && height == m_height) return;

    m_width  = width;
    m_height = height;

    Invalidate(width, height);
  }
}