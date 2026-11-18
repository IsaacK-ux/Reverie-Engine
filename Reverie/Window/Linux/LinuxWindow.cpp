#include "LinuxWindow.hpp"

#include "Event/KeyEvent.hpp"
#include "Event/MouseEvent.hpp"
#include "Event/WindowEvents.hpp"

namespace Reverie
{
  LinuxWindow::LinuxWindow(const WindowProperties& properties)
  :  m_properties(properties)
  { 
    Init(properties);
   }

  void LinuxWindow::Init(const WindowProperties &properties)
  {
    if (!glfwInit())
    {
      std::cout << "FAILED TO START GLFW" << "\n";
      return;
    }
      
    m_window = glfwCreateWindow((int)properties.width, (int)properties.height,
                                properties.name.c_str(), nullptr, nullptr);
    if (m_window == nullptr)
    {
      std::cout << "FAILED TO CREATE WINDOW" << "\n";
      return;
    }

    glfwSetWindowUserPointer(m_window, &m_properties);

    // window close callback
    glfwSetWindowCloseCallback(m_window, [](GLFWwindow* window)
    {
      WindowProperties& data = *(WindowProperties*)glfwGetWindowUserPointer(window);

      WindowCloseEvent event;
      data.EventCallback(event);
    });

    // window resize callback
    glfwSetWindowSizeCallback(m_window, [](GLFWwindow* window, int width, int height) 
    {
      WindowProperties& data = *(WindowProperties*)glfwGetWindowUserPointer(window);

      WindowResizeEvent event((uint32_t)width, (uint32_t)height);
      data.EventCallback(event);
    });

    glfwSetKeyCallback(m_window, [](GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/)
		{
			WindowProperties& data = *(WindowProperties*)glfwGetWindowUserPointer(window);

			switch (action)
			{
				case GLFW_PRESS:
				{
					KeyPressedEvent event(key, 0);
					data.EventCallback(event);
					break;
				}
				case GLFW_RELEASE:
				{
					KeyReleasedEvent event(key);
					data.EventCallback(event);
					break;
				}
				case GLFW_REPEAT:
				{
					KeyPressedEvent event(key, true);
					data.EventCallback(event);
					break;
				}
			}
		});

		glfwSetCharCallback(m_window, [](GLFWwindow* window, unsigned int keycode)
		{
			WindowProperties& data = *(WindowProperties*)glfwGetWindowUserPointer(window);

			KeyTypedEvent event(keycode);
			data.EventCallback(event);
		});

		glfwSetMouseButtonCallback(m_window, [](GLFWwindow* window, int button, int action, int /*mods*/)
		{
			WindowProperties& data = *(WindowProperties*)glfwGetWindowUserPointer(window);

			switch (action)
			{
				case GLFW_PRESS:
				{
					MouseButtonPressedEvent event(button);
					data.EventCallback(event);
					break;
				}
				case GLFW_RELEASE:
				{
					MouseButtonReleasedEvent event(button);
					data.EventCallback(event);
					break;
				}
			}
		});

		glfwSetScrollCallback(m_window, [](GLFWwindow* window, double xOffset, double yOffset)
		{
			WindowProperties& data = *(WindowProperties*)glfwGetWindowUserPointer(window);

			MouseScrolledEvent event((float)xOffset, (float)yOffset);
			data.EventCallback(event);
		});

		glfwSetCursorPosCallback(m_window, [](GLFWwindow* window, double xPos, double yPos)
		{
			WindowProperties& data = *(WindowProperties*)glfwGetWindowUserPointer(window);

			MouseMovedEvent event((float)xPos, (float)yPos);
			data.EventCallback(event);
		});
  }

  void LinuxWindow::SwapBuffer()
  {
    glfwSwapBuffers(m_window);
    glfwPollEvents();
  }

	void LinuxWindow::SetVsync(bool enable)
  {
    m_properties.vsync = enable;

    enable ? glfwSwapInterval(1) 
           : glfwSwapInterval(0);
  }

	void LinuxWindow::SetMouseInputMode(const bool enable)
	{
		m_properties.mouseInputMode = enable;

    enable ? glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL)
           : glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	}
}