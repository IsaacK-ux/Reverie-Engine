#pragma once

#include "Window/Window.hpp"
#include "Time/Timestep.hpp"
#include "Layer/LayerStack.hpp"

#include "RHI/DeviceFactory.hpp"
#include "Renderer/Renderer.hpp"

#include "UI/RayTracerUI.hpp"
#include "UI/Renderer3DUI.hpp"
#include "UI/Renderer2DUI.hpp"

#include "Event/WindowEvents.hpp"

#include "Camera/Camera.hpp"
#include "Scene/Scene.hpp"

namespace Reverie
{
  class Application
  {
  public:
    Application();

    void Run();
    void OnEvent(Event& event);
    void PushLayer(Layer* layer);
    void PushOver(Layer* layer);

    bool WindowClose();

    static Application& GetApplication() { return *m_instance; }
    Window&             GetWindow()      { return *m_window;   }
    Device&             GetDevice()      { return *m_device;   }
    Renderer&           GetRenderer()    { return *m_renderer; }
    Camera&             GetCamera()      { return  m_camera;   }
    Scene&              GetScene()       { return  m_scene;    }

  private:
    static Application*          m_instance;
    std::unique_ptr<Window>      m_window;
    std::unique_ptr<Device>      m_device;
    std::unique_ptr<Renderer>    m_renderer;

    LayerStack    m_layerStack;
    Camera        m_camera;
    Scene         m_scene;

    bool m_Running = true;
  };
}