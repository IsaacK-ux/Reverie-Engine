#include "GLDevice.hpp"

#include "GLShader/GLShader.hpp"
#include "GLRenderCommand.hpp"
#include "GLComputeShader.hpp"
#include "GLFramebuffer.hpp" 
#include "GLContext.hpp"
#include "GLTexture.hpp"
#include "GLBuffer.hpp"
#include "GLMesh.hpp"

namespace Reverie
{
  std::unique_ptr<Mesh> GLDevice::CreateMesh(const std::vector<Vertex> vertices,
                                             const std::vector<unsigned int> indices,
                                             const std::vector<MeshTexture> texture)
  {
    return std::make_unique<GLMesh>(vertices, indices, texture);
  }

  std::unique_ptr<Context> GLDevice::CreateContext(GLFWwindow* window)
  {
    return std::make_unique<GLContext>(window);
  }

  std::unique_ptr<RenderCommand> GLDevice::CreateRenderCommand()
  {
    return std::make_unique<GLRenderCommand>();
  }

  std::unique_ptr<Buffer> GLDevice::CreateBuffer(size_t size, BufferUsage usage)
  {
    return std::make_unique<GLBuffer>(size, usage);
  }

  std::unique_ptr<Texture> GLDevice::CreateTexture(uint32_t width, uint32_t height, TextureFormat format)
  {
    return std::make_unique<GLTexture>(width, height, format);
  }

  std::unique_ptr<Framebuffer> GLDevice::CreateFramebuffer(uint32_t width, uint32_t height)
  {
    return std::make_unique<GLFramebuffer>(width, height);
  }

  std::unique_ptr<ComputeShader> GLDevice::CreateComputeShader(const char *path)
  {
    return std::make_unique<GLComputeShader>(path);
  }
  
  std::unique_ptr<Shader> GLDevice::CreateShader(const char *VertexShaderPath, const char *FragmentShaderPath)
  {
    return std::make_unique<GLShader>(VertexShaderPath, FragmentShaderPath);
  }
}