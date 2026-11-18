#include "RayTracer.hpp"

namespace Reverie
{
  void RayTracer::SetDevice(Device* device)
  {
    if(m_device != nullptr) return;
    m_device = device;

    m_computeShader  = device->CreateComputeShader("Reverie/Assets/Shaders/raytracer.comp");
    m_outputTex      = device->CreateTexture(1, 1, TextureFormat::RGBA32F);
    m_accumTex       = device->CreateTexture(1, 1, TextureFormat::RGBA32F);

    m_sphereBuffer   = device->CreateBuffer(sizeof(Sphere)   * 256   , BufferUsage::Dynamic);
    m_triangleBuffer = device->CreateBuffer(sizeof(Triangle) * 75536 , BufferUsage::Dynamic);
    m_bvhBuffer      = device->CreateBuffer(sizeof(BVHNode)  * 41072 , BufferUsage::Dynamic);
    m_materialBuffer = device->CreateBuffer(sizeof(Material) * 256   , BufferUsage::Dynamic);
  }
  
  void RayTracer::Resize(uint32_t width, uint32_t height)
  {
    if(width == 0 || height == 0) return;
    if(m_width == width && m_height == height) return;

    m_width = width;
    m_height = height;

    m_outputTex->Resize(width, height);
    m_accumTex->Resize(width, height);
  }

  void RayTracer::UploadSceneBuffers(const Scene& scene)
  {
    if (!m_sceneDirty && (int)scene.spheres.size() == m_lastObjCount)
      return;

    m_sphereBuffer->Upload(
      scene.spheres.data(),
      scene.spheres.size() * sizeof(Sphere));

    m_materialBuffer->Upload(
      scene.materials.data(),
      scene.materials.size() * sizeof(Material));

    if (!scene.triangles.empty()) 
    {
      m_triangleBuffer->Upload(
        scene.triangles.data(),
        scene.triangles.size() * sizeof(Triangle));
        
      m_bvhBuffer->Upload(
        scene.bvhNodes.data(),
        scene.bvhNodes.size() * sizeof(BVHNode));
    }

    m_lastObjCount = (int)scene.spheres.size();
    m_sceneDirty   = false;
  }

  void RayTracer::Render(const Scene& scene, const Camera& camera)
  {
    if (!m_device || !m_computeShader) return;

    //Upload geometry (skipped if nothing changed)
    UploadSceneBuffers(scene);

    //Bind SSBOs to their slots
    m_sphereBuffer->Bind(0);
    m_materialBuffer->Bind(1);
    m_triangleBuffer->Bind(2);
    m_bvhBuffer->Bind(3);
    
    //Bind output + accumulation images
    m_outputTex->BindAsImage(0, TextureAccess::ReadWrite);
    m_accumTex->BindAsImage (1, TextureAccess::ReadWrite);
    
    //Set all uniforms
    m_computeShader->Bind();
    SetCameraUniforms(camera);
    
    m_computeShader->SetInt    ("u_TriCount"     , (int)scene.triangles.size());
    m_computeShader->SetInt    ("u_BVHNodeCount" , (int)scene.bvhNodes.size() );
    m_computeShader->SetInt    ("u_FrameIndex"   , (int)m_frameIndex          );
    m_computeShader->SetInt    ("u_sphereCount"  , (int)scene.spheres.size()  );
    m_computeShader->SetInt    ("u_ClearAccum"   , m_frameIndex == 1 ? 1 : 0  );
    m_computeShader->SetFloat3 ("u_SkyColor"     , scene.SkyColor             );

    //Dispatch one thread per pixel (16×16 tiles)
    uint32_t tilesX = (m_width  + 15) / 16;
    uint32_t tilesY = (m_height + 15) / 16;

    m_computeShader->Dispatch(tilesX, tilesY, 1);
    m_computeShader->MemoryBarrier();
    m_computeShader->Unbind();

    //reset accumulation
    if (m_settings.Accumulation)
      m_frameIndex++;
    else
      ResetFrameIndex();
  }

  void RayTracer::SetCameraUniforms(const Camera& camera)
  {
    const float halfTanFovY = tanf(Math::radians(camera.Zoom) / 2.0f);
    const float aspectRatio = float(m_width) / float(m_height);

    m_computeShader->SetFloat3 ("u_CameraPos",   camera.Position );
    m_computeShader->SetFloat3 ("u_CameraFront", camera.Front    );
    m_computeShader->SetFloat3 ("u_CameraRight", camera.Right    );
    m_computeShader->SetFloat3 ("u_CameraUp",    camera.Up       );
    m_computeShader->SetFloat  ("u_HalfTanFovY", halfTanFovY     );
    m_computeShader->SetFloat  ("u_AspectRatio", aspectRatio     );
  }

  void RayTracer::ResetFrameIndex()
  {
    m_frameIndex = 1;
    m_sceneDirty = true;
  }

  TextureID RayTracer::GetImage() const
  {
    return m_outputTex
      ? m_outputTex->GetNativeHandle()
      : (TextureID)0;
  }
}
