#include "DeviceFactory.hpp"

#include "OpenGL/GLDevice.hpp"
#include "Vulkan/VKDevice.hpp"

namespace Reverie
{
  std::unique_ptr<Device> DeviceFactory::Create(const APIBackend& backend)
  {
    currentBackend = backend;
    switch (backend)
    {
      case APIBackend::OpenGL: return CreateOpenGLDevice(); break;
      case APIBackend::Vulkan: return CreateVulkanDevice(); break;
    }

    std::cout << "ERROR BACKEND NOT FOUND" << "\n";
    return nullptr;
  }

  std::unique_ptr<Device> DeviceFactory::CreateOpenGLDevice()
  {
    return std::make_unique<GLDevice>();
  }

  std::unique_ptr<Device> DeviceFactory::CreateVulkanDevice()
  {
    return std::make_unique<VKDevice>();
  }
}