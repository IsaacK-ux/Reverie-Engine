#include "Window.hpp"
#include "Linux/LinuxWindow.hpp"

namespace Reverie
{
  std::unique_ptr<Window> Window::Create(const WindowProperties& properties)
  {
    switch (properties.platform)
    {
      case Platform::Linux   : return std::make_unique<LinuxWindow>(properties); break;
      case Platform::Windows : return nullptr; break;
      case Platform::Mac     : return nullptr; break;
    }

    std::cout << "NO PLAFORM SELECTED" << "\n";
    return nullptr;
  }
}