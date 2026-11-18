#pragma once

#include "Mesh.hpp"
#include "Buffer.hpp"
#include "Shader/Shader.hpp"
#include "Context.hpp"
#include "Texture.hpp"
#include "Framebuffer.hpp"
#include "RenderCommand.hpp"
#include "ComputeShader.hpp"

#include <memory>

namespace Reverie
{
  enum APIBackend
  {
    OpenGL = 0,
    Vulkan = 1,
  };
  
  class Device
  {
  public:
    virtual std::unique_ptr<Mesh> CreateMesh(const std::vector<Vertex> vertices,
                                             const std::vector<unsigned int> indices,
                                             const std::vector<MeshTexture> texture) = 0;

    virtual std::unique_ptr<Context> CreateContext(GLFWwindow* window) = 0;
    virtual std::unique_ptr<RenderCommand> CreateRenderCommand() = 0;

    virtual std::unique_ptr<Buffer> CreateBuffer(size_t size, BufferUsage usage) = 0;
    virtual std::unique_ptr<Texture> CreateTexture(uint32_t width, uint32_t hight, TextureFormat format) = 0;
    virtual std::unique_ptr<Framebuffer> CreateFramebuffer(uint32_t width, uint32_t height) = 0;
    
    virtual std::unique_ptr<ComputeShader> CreateComputeShader(const char* path) = 0;
    virtual std::unique_ptr<Shader>        CreateShader(const char* VertexShaderPath, const char* FragmentShaderPath) = 0;
  };
}