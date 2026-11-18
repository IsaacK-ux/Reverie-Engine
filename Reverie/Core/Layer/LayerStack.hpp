#pragma once

#include "Layer.hpp"


namespace Reverie
{
  class LayerStack
  {
  public:
    LayerStack();
    ~LayerStack();

    void PushLayer(Layer* layer);
    void PushOverLay(Layer* overlay);
    void Poplayer(Layer* layer);
    void PopOverLayer(Layer* overlay);

    std::vector<Layer*>::iterator begin() { return m_layers.begin(); }
    std::vector<Layer*>::iterator end() { return m_layers.end(); }

  private:
    std::vector<Layer*> m_layers;
    std::vector<Layer*>::iterator m_layerInsert;
  };
  

  
}