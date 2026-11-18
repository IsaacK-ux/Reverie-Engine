#include "Vender/GL/glew.h"
#include "GLRenderCommand.hpp"

namespace Reverie
{
  GLRenderCommand::GLRenderCommand()
  {
    Init();
  }

  void GLRenderCommand::Init()
  {
    glEnable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  }

  void GLRenderCommand::Clear()
  {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  }

  void GLRenderCommand::SetClearColor(const Math::vec4<float> color)
  {
    glClearColor(color.x, color.y, color.z, color.w);
  }

  void GLRenderCommand::Resize(uint32_t width, uint32_t height)
  {
    glViewport(0, 0, width, height);
  }
}