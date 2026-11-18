#pragma once

#include "Event/Event.hpp"
#include <string>

namespace Reverie
{
  class Layer
  {
  protected:
    std::string m_name;

  public:
    Layer(const std::string& name = "layer");
    virtual ~Layer() = default;

    virtual void OnAttach() = 0;
    virtual void OnDetach() = 0;
    virtual void OnUpdate(float dt) = 0;
    virtual void OnEvent(Event& event) = 0;

    inline const std::string& GetName() const { return m_name; }
  };  
}