#pragma once

#include "Renderer/Renderer.hpp"

namespace Reverie
{
  class RayTracer : public Renderer
  {
  public:
    void Resize(uint32_t width, uint32_t height) override;
    void SetDevice(Device* device) override;
    void Render(const Scene& scene, const Camera& camera) override;
    void ResetFrameIndex() override;

    Settings& GetSettings()   override { return m_settings;   }
    uint32_t  GetFrameIndex() override { return m_frameIndex; }
    TextureID GetImage() const override;

    void UploadSceneBuffers(const Scene& scene);
    void SetCameraUniforms(const Camera& camera);

  private:
    uint32_t m_width      = 1;
    uint32_t m_height     = 1;
    uint32_t m_frameIndex = 1;

    Settings m_settings;
    
    Device*                        m_device         = nullptr;
    std::unique_ptr<ComputeShader> m_computeShader  = nullptr;
    std::unique_ptr<Texture>       m_outputTex      = nullptr;
    std::unique_ptr<Texture>       m_accumTex       = nullptr;
    std::unique_ptr<Buffer>        m_sphereBuffer   = nullptr;
    std::unique_ptr<Buffer>        m_materialBuffer = nullptr;
    std::unique_ptr<Buffer>        m_triangleBuffer = nullptr;
    std::unique_ptr<Buffer>        m_bvhBuffer      = nullptr; 
    
    bool m_sceneDirty   = true;
    int m_lastObjCount  = -1;
  };
}