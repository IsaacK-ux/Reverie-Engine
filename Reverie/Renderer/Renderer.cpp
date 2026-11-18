#include "Renderer.hpp"

#include "Renderer3D/Renderer3D.hpp"
#include "RayTracer/RayTracer.hpp"

namespace Reverie
{
  std::unique_ptr<Renderer> Renderer::Create(const RenderBackend &RenderBackend)
  {
    currentRenderBackend = RenderBackend;
    switch (RenderBackend)
    {
      case RenderBackend::Ray_Tracer  : return std::make_unique<RayTracer>() ; break;
      case RenderBackend::Renderer_3D : return std::make_unique<Renderer3D>(); break;
      case RenderBackend::Renderer_2D : return nullptr; break;
    }

    std::cout << "ERROR FAILD TO CREATE RENDERER" << "\n";
    return nullptr;
  }
}