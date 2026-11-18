#pragma once

#include "Window/Window.hpp"
#include "GLFW/glfw3.h"

#include <iostream>

namespace Reverie
{
  class LinuxWindow : public Window
  {
  public:
    LinuxWindow(const WindowProperties& properties);

    uint32_t GetWidth() const override { return m_properties.width; }
    uint32_t GetHeight() const override { return m_properties.height; }

    GLFWwindow* GetNativeWindow() const override { return m_window; }

    void SetVsync(bool enable) override;
    void SetMouseInputMode(const bool enable) override;
    bool IsVsync() const override { return m_properties.vsync; }

    void SwapBuffer() override;
    void EventCallback(const EventCallbackFn& callback) override { m_properties.EventCallback = callback; }

  private:
    void Init(const WindowProperties& properties);

  private:
    GLFWwindow* m_window;
    WindowProperties m_properties;
  };
}