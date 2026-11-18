#pragma once

#include "GLFW/glfw3.h"

namespace Reverie
{
  class Timestep
  {
  private:
    float m_time;
    float currentFrame;
    float lastFrame;

  public:
    Timestep(float time = 0.0f)
    : m_time(time) 
    {
      currentFrame = glfwGetTime();
      m_time = currentFrame - lastFrame;
      lastFrame = currentFrame;
    }

    float time() const { return currentFrame; }
    float GetSeconds() const { return m_time; }
    float GetMilliseconds() const { return m_time * 1000.0f; }
  };
}