#pragma once

#include "RHI/RenderCommand.hpp"

namespace Reverie
{
  class GLRenderCommand : public RenderCommand
  {
  public:
    GLRenderCommand();
    
    void Clear() override;
    void SetClearColor(const Math::vec4<float> color)  override;
    void Resize(uint32_t width, uint32_t height) override;

  private:
    void Init();
  };
}