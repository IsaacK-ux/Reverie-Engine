#include "Application.hpp"

namespace Reverie
{
  Application* Application::m_instance = nullptr;

  Application::Application()
  : m_camera({0.0f, 0.0f, 10.0f}, {0.0f, 1.0f, 0.0f},
             -90.0f, 0.0f)
  {
    m_instance = this;

    m_window   = std::unique_ptr<Window>(Window::Create());
    m_device   = std::unique_ptr<Device>(DeviceFactory::Create(OpenGL));
    m_renderer = std::unique_ptr<Renderer>(Renderer::Create(Ray_Tracer));
    
    GetWindow().EventCallback([this](Event& e) { OnEvent(e); });
    GetWindow().SetVsync(false);

    GetDevice().CreateContext(GetWindow().GetNativeWindow());
    GetRenderer().SetDevice(&GetDevice());

    switch (GetRenderer().GetCurrentRenderBackend())
    {
      case Ray_Tracer  : PushLayer (new RayTracerUI() ) ; break;
      case Renderer_3D : PushLayer (new Renderer3DUI()) ; break;
      case Renderer_2D : PushLayer (new Renderer2DUI()) ; break;
    }
  }

  void Application::OnEvent(Event& event)
  {
    EventDispatcher dispatcher(event);
    dispatcher.Dispatch<WindowCloseEvent> ([this](WindowCloseEvent&) { return WindowClose(); });

    for (auto it = m_layerStack.end(); it != m_layerStack.begin();)
    {
      (*--it)->OnEvent(event);
      if (event.Handled) break;
    }
  }

  void Application::PushLayer(Layer *layer)
  {
    m_layerStack.PushLayer(layer);
    layer->OnAttach();
  }

  void Application::PushOver(Layer *layer)
  {
    m_layerStack.PopOverLayer(layer);
    layer->OnAttach();
  }

  bool Application::WindowClose()
  {
    m_Running = false;
    return true;
  }

  void Application::Run()
  {
    while (m_Running)
    {
      Timestep time;
      float dt = time.GetSeconds();

      for(auto layer : m_layerStack)
        layer->OnUpdate(dt);

      GetWindow().SwapBuffer();
    }
  }
}