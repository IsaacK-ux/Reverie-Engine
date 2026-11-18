#pragma once

#include "Event/Event.hpp"
#include <memory>

struct GLFWwindow;

namespace Reverie
{
  using EventCallbackFn = std::function<void(Event&)>;

  enum Platform
  {
    Linux   = 0,
    Windows = 1,
    Mac     = 2
  };

  struct WindowProperties
  {
    std::string name  = "Reverie";
    Platform platform = Platform::Linux;

    std::function<void(Event&)> EventCallback;

    uint32_t width    = 800;
    uint32_t height   = 600;

    bool vsync          = true;
    bool mouseInputMode = true;
  };

  class Window
  {
  public:
    virtual uint32_t GetWidth() const = 0;
    virtual uint32_t GetHeight() const = 0;
    virtual GLFWwindow* GetNativeWindow() const = 0;

    virtual void SwapBuffer() = 0;
    virtual void EventCallback(const EventCallbackFn& callback) = 0;

    virtual void SetVsync(bool enable)  = 0;
    virtual void SetMouseInputMode(const bool enable) = 0;
    virtual bool IsVsync() const = 0;

    Platform GetCurrentPlatform() const { return properties.platform; }

    static std::unique_ptr<Window> Create(const WindowProperties& properties = WindowProperties());

  private:
    WindowProperties properties;
  };
}