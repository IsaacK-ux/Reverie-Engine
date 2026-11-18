#pragma once

#include "Core/Layer/LayerStack.hpp"
#include "Scene/BVH.hpp"

#include "Event/KeyEvent.hpp"
#include "Event/MouseEvent.hpp"
#include "Event/WindowEvents.hpp"

#include <string>
#include <algorithm>
#include <filesystem>

namespace Reverie { class Application; }

namespace Reverie
{
  class RayTracerUI : public Layer
  {
  public:
    RayTracerUI() = default;
    ~RayTracerUI() override = default;

    void OnAttach() override;
    void OnDetach() override;
    void OnUpdate(float dt) override;
    void OnEvent(Event& event) override;
    void RefreshDirectory();

  private:
    void DrawMenuBar        (Application& app);
    void DrawViewport       (Application& app, float dt);
    void Draw1              (Application& app);
    void Draw2              (Application& app);
    void Draw3              (Application& app);
    void DrawContentBrowser (Application& app);
    void Overlay            (float dt, Application& app);

    bool OnMousePressedEvent  (MouseButtonPressedEvent&  event);
    bool OnMouseReleasedEvent (MouseButtonReleasedEvent& event);
    bool OnMouseMovededEvent  (MouseMovedEvent&          event);
    bool OnMouseScrolledEvent (MouseScrolledEvent&       event);
    bool OnKeyPressEvent      (KeyPressedEvent&          event);
    bool OnKeyReleaseEvent    (KeyReleasedEvent&         event);
    bool OnWindowResize       (WindowResizeEvent&        event);

  private:
    struct FileEntry
    {
      std::string name;
      std::string fullPath;
      bool isDirectory = false;
    };

    std::vector<FileEntry> m_dirEntries;

    float m_resizeTimer        = 0.0f;

    uint32_t m_viewport_width  = 1;
    uint32_t m_viewport_height = 1;
    uint32_t m_pendingWidth    = 1;
    uint32_t m_pendingHeight   = 1;

    bool m_1 = true;
    bool m_2 = true;
    bool m_3 = true;
    bool m_4 = true;
    bool m_5 = true;
    bool m_showFileBrowser = false;

    int m_selectedSphereIndex   = -1;
    int m_selectedEntityIndex   = -1;
    int m_selectedMaterialIndex = -1;

    bool m_UniformScale = true;

    Math::vec3<float> m_Position = {0.0f, 0.0f, 0.0f};
    Math::vec3<float> m_Rotation = {0.0f, 0.0f, 0.0f};
    Math::vec3<float> m_Scale    = {1.0f, 1.0f, 1.0f};

    // Rebuild transform matrix
    float toRad;
    Math::mat4 T;
    Math::mat4 Rx;
    Math::mat4 Ry;
    Math::mat4 Rz;
    Math::mat4 S;

    std::string m_currentPath  = ".";
    std::string m_selectedFile;

    char m_pathBuffer[512]      = "";
    char m_searchBuffer[256]    = "";
    char m_hierarchySearch[256] = "";

    // =====================================================
    // FPS COUNTER
    // =====================================================
    float m_FPSAccum  = 0.0f;
    int   m_FPSFrames = 0;
    float m_LastFPS   = 0.0f;
  };  
}