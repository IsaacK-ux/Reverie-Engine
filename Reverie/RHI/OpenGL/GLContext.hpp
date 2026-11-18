#pragma once

#include "Vender/GL/glew.h"
#include "GLFW/glfw3.h"

#include "RHI/Context.hpp"

namespace Reverie
{
  class GLContext : public Context
  {
  public:
    GLContext(GLFWwindow* window);
    ~GLContext() override = default;

  private:
    void Init(GLFWwindow* window);
  };
}