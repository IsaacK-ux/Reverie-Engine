#include "VKDevice.hpp"

namespace Reverie
{
  std::unique_ptr<Mesh> VKDevice::CreateMesh(const std::vector<Vertex> vertices, const std::vector<unsigned int> indices, const std::vector<MeshTexture> texture)
  {
    return nullptr;
  }

  std::unique_ptr<Context> VKDevice::CreateContext(GLFWwindow* window)
  {
    return nullptr;
  }

  std::unique_ptr<RenderCommand> VKDevice::CreateRenderCommand()
  {
    return nullptr;
  }

  std::unique_ptr<Buffer> VKDevice::CreateBuffer(size_t size, BufferUsage usage)
  {
    return nullptr;
  }

  std::unique_ptr<Texture> VKDevice::CreateTexture(uint32_t width, uint32_t height, TextureFormat format)
  {
    return nullptr;
  }

  std::unique_ptr<Framebuffer> VKDevice::CreateFramebuffer(uint32_t width, uint32_t height)
  {
    return nullptr;
  }

  std::unique_ptr<ComputeShader> VKDevice::CreateComputeShader(const char *path)
  {
    return nullptr;
  }
  
  std::unique_ptr<Shader> VKDevice::CreateShader(const char *VertexShaderPath, const char *FragmentShaderPath)
  {
    return nullptr;
  }
}