#pragma once

#include "RHI/Device.hpp"

namespace Reverie
{
  class VKDevice : public Device
  {
  public:
    std::unique_ptr<Mesh> CreateMesh(const std::vector<Vertex> vertices,
                                     const std::vector<unsigned int> indices,
                                     const std::vector<MeshTexture> texture) override;
    std::unique_ptr<Context> CreateContext(GLFWwindow* window) override;
    std::unique_ptr<RenderCommand> CreateRenderCommand() override;
    std::unique_ptr<Buffer>  CreateBuffer(size_t size, BufferUsage usage) override; 
    std::unique_ptr<Texture> CreateTexture(uint32_t width, uint32_t height, TextureFormat format) override; 
    std::unique_ptr<Framebuffer> CreateFramebuffer(uint32_t width, uint32_t height) override;
    std::unique_ptr<ComputeShader> CreateComputeShader(const char* path) override;
    std::unique_ptr<Shader>        CreateShader(const char* VertexShaderPath, const char* FragmentShaderPath) override;
  };
}