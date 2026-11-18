#pragma once

#include <functional>
#include <string>

namespace Reverie
{
  enum EventType
  {
    WindowClosed,
    WindowResize,

    MouseMoved,
    MouseScrolled,
    MouseButtonPressed,
    MouseButtonReleased,

    KeyPressed,
    KeyReleased,
    KeyTyped,
  };

#define EVENT_CLASS_TYPE(type) static EventType GetStaticType() { return type; } \
                               EventType GetEventType() const override { return GetStaticType(); } \
                               const char* GetName() const override  { return #type; }

  class Event
  {
  public:
    bool Handled = false;

    virtual EventType GetEventType() const = 0;
    virtual const char* GetName() const = 0;
  };

  class EventDispatcher
  {
  public:
    EventDispatcher(Event& event)
    : m_event(event) {}

    template<typename T>
    using EventCallbackFn = std::function<bool(T&)>;

    template<typename T>
    bool Dispatch(EventCallbackFn<T> func)
    {
      if(m_event.GetEventType() == T::GetStaticType())
      {
        m_event.Handled = func(*(T*)&m_event);
        return true;
      }
      return false;
    }

  private:
    Event& m_event;
  };
}