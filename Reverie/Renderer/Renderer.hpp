#pragma once

#include "Camera/Camera.hpp"
#include "Scene/Scene.hpp"
#include "RHI/Device.hpp"

namespace Reverie
{
  enum RenderBackend
  {
    Ray_Tracer  = 0,
    Renderer_3D = 1,
    Renderer_2D = 2
  };

  // for use in the rayTracer
  struct Settings
  {
    bool Accumulation = true;
  };

  class Renderer
  {
  public:
    virtual void Resize(uint32_t width, uint32_t height) = 0;
    virtual void SetDevice(Device* device) = 0;
    virtual void Render(const Scene& scene, const Camera& camera) = 0;
    virtual void ResetFrameIndex() = 0;

    virtual Settings& GetSettings()    = 0;
    virtual uint32_t  GetFrameIndex()  = 0;
    virtual TextureID GetImage() const = 0;

    RenderBackend GetCurrentRenderBackend() const { return currentRenderBackend; }
    static std::unique_ptr<Renderer> Create(const RenderBackend& RenderBackend);

  private:
    inline static RenderBackend currentRenderBackend;
  };
}