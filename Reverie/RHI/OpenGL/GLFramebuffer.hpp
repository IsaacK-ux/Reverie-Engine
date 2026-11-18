#pragma once

#include "RHI/Framebuffer.hpp"
#include <iostream>

namespace Reverie
{
  class GLFramebuffer : public Framebuffer
  {
    private:
      uint32_t m_RendererID;
      uint32_t m_colorAttachment;
      uint32_t m_depthAttachment;
      
      uint32_t m_width;
      uint32_t m_height;

    public:
      GLFramebuffer(uint32_t width, uint32_t height);
      ~GLFramebuffer();

      void Bind() override;
      void Unbind() override;

      void Resize(uint32_t width, uint32_t height) override;

      uint32_t GetColorAttachment() const override { return m_colorAttachment; }
      uint32_t GetDepthAttachment() const override { return m_depthAttachment; }

    private:
      void Invalidate(uint32_t width, uint32_t height);
  };
}