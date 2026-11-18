#pragma once

#include "Device.hpp"

namespace Reverie
{
  class DeviceFactory
  {
  public:
    ~DeviceFactory() = default;
    
    static std::unique_ptr<Device> Create(const APIBackend& backend);
    APIBackend GetCurrentBackend() const { return currentBackend; }

  private:
    inline static APIBackend currentBackend;

    static std::unique_ptr<Device> CreateOpenGLDevice();
    static std::unique_ptr<Device> CreateVulkanDevice();

  };
}