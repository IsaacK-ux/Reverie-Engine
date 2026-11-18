#pragma once

#include "Renderer/Renderer.hpp"

namespace Reverie
{
  class Renderer3D : public Renderer
  {
  public:
    void Resize(uint32_t width, uint32_t height) override;
    void SetDevice(Device* device) override;

    void Render(const Scene& scene, const Camera& camera) override;
    void ResetFrameIndex()  override {}

    Settings& GetSettings()   override {}
    uint32_t  GetFrameIndex() override {}
    TextureID GetImage() const override;

  private:
    uint32_t m_width;
    uint32_t m_height;

    Camera m_camera;

    Math::mat4 m_view;
    Math::mat4 m_projection;

    Math::vec4<float> m_color = {0.2f, 0.2f, 0.2f, 1.0f};

    Device* m_device                               = nullptr;
    std::unique_ptr<RenderCommand> m_renderCommand = nullptr;
    std::unique_ptr<Framebuffer>   m_framebuffer   = nullptr;
    std::unique_ptr<Shader>        m_shader        = nullptr;

    void SetUniforms();
  };
}