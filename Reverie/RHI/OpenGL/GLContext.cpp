#include "GLContext.hpp"

namespace Reverie
{
  GLContext::GLContext(GLFWwindow* window)
  {
    Init(window);
  }

  void GLContext::Init(GLFWwindow* window)
  {
    glfwMakeContextCurrent(window);

    if(glewInit() != GLEW_OK)
    {
      std::cout << "FAILD TO CREATE CONTEXT" << "\n";
      return;
    }  
  }
}