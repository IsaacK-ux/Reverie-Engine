#pragma once

#include "Event.hpp"
#include <stdint.h>

namespace Reverie
{
  class WindowCloseEvent : public Event
  {
  public:
    EVENT_CLASS_TYPE(WindowClosed)
  };

  class WindowResizeEvent : public Event
  {
  public:
    WindowResizeEvent(uint32_t width, uint32_t height)
    : m_width(width), m_height(height) {}

    uint32_t GetWidth() { return m_width; }
    uint32_t GetHeight() { return m_height; }

    EVENT_CLASS_TYPE(WindowResize)

  private:
    uint32_t m_width;
    uint32_t m_height;
  };
}