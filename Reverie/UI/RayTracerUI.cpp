#include "RayTracerUI.hpp"
#include "Core/Application.hpp"

#include <imgui.h>
#include <imgui_internal.h>
#include <backends/imgui_impl_opengl3.h>
#include <backends/imgui_impl_glfw.h>

#define BIND_EVENT(x) std::bind(&x, this, std::placeholders::_1)

namespace Reverie
{
  static ImGuiKey ToImguiKey(int key)
  {
    switch (key)
    {
      case GLFW_KEY_W:            return ImGuiKey_W;
      case GLFW_KEY_A:            return ImGuiKey_A;
      case GLFW_KEY_S:            return ImGuiKey_S;
      case GLFW_KEY_D:            return ImGuiKey_D;
      case GLFW_KEY_C:            return ImGuiKey_C;
      case GLFW_KEY_Z:            return ImGuiKey_Z;
      case GLFW_KEY_BACKSPACE:    return ImGuiKey_Backspace;
      case GLFW_KEY_SPACE:        return ImGuiKey_Space;
      case GLFW_KEY_LEFT_SHIFT:   return ImGuiKey_LeftShift;
      case GLFW_KEY_LEFT_CONTROL: return ImGuiKey_LeftCtrl;
      case GLFW_KEY_UP:           return ImGuiKey_UpArrow;
      case GLFW_KEY_DOWN:         return ImGuiKey_DownArrow;
      case GLFW_KEY_LEFT:         return ImGuiKey_LeftArrow;
      case GLFW_KEY_RIGHT:        return ImGuiKey_RightArrow;
      case GLFW_KEY_ESCAPE:       return ImGuiKey_Escape;
      default:                    return ImGuiKey_None;
    }
  }

  static void ApplyStyle()
  {
    ImGuiStyle& s = ImGui::GetStyle();

    s.WindowPadding      = ImVec2(8,  8);
    s.FramePadding       = ImVec2(8,  4);
    s.CellPadding        = ImVec2(6,  4);
    s.ItemSpacing        = ImVec2(8,  4);
    s.ItemInnerSpacing   = ImVec2(4,  4);
    s.IndentSpacing      = 16.0f;
    s.ScrollbarSize      = 10.0f;
    s.GrabMinSize        = 8.0f;

    s.WindowRounding     = 2.0f;
    s.ChildRounding      = 2.0f;
    s.FrameRounding      = 2.0f;
    s.PopupRounding      = 2.0f;
    s.ScrollbarRounding  = 2.0f;
    s.GrabRounding       = 2.0f;
    s.TabRounding        = 2.0f;

    s.WindowBorderSize   = 1.0f;
    s.FrameBorderSize    = 0.0f;
    s.PopupBorderSize    = 1.0f;

    ImVec4* c = s.Colors;

    // Base window colours — dark charcoal like UE
    c[ImGuiCol_WindowBg]             = ImVec4(0.13f, 0.13f, 0.14f, 1.00f);
    c[ImGuiCol_ChildBg]              = ImVec4(0.11f, 0.11f, 0.12f, 1.00f);
    c[ImGuiCol_PopupBg]              = ImVec4(0.16f, 0.16f, 0.17f, 1.00f);
    c[ImGuiCol_Border]               = ImVec4(0.08f, 0.08f, 0.09f, 1.00f);
    c[ImGuiCol_BorderShadow]         = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

    // Frame (inputs, sliders, checkboxes)
    c[ImGuiCol_FrameBg]              = ImVec4(0.09f, 0.09f, 0.10f, 1.00f);
    c[ImGuiCol_FrameBgHovered]       = ImVec4(0.18f, 0.18f, 0.20f, 1.00f);
    c[ImGuiCol_FrameBgActive]        = ImVec4(0.07f, 0.07f, 0.08f, 1.00f);

    // Title bar
    c[ImGuiCol_TitleBg]              = ImVec4(0.09f, 0.09f, 0.10f, 1.00f);
    c[ImGuiCol_TitleBgActive]        = ImVec4(0.09f, 0.09f, 0.10f, 1.00f);
    c[ImGuiCol_TitleBgCollapsed]     = ImVec4(0.09f, 0.09f, 0.10f, 0.80f);

    // Menu / scrollbar
    c[ImGuiCol_MenuBarBg]            = ImVec4(0.09f, 0.09f, 0.10f, 1.00f);
    c[ImGuiCol_ScrollbarBg]          = ImVec4(0.09f, 0.09f, 0.10f, 1.00f);
    c[ImGuiCol_ScrollbarGrab]        = ImVec4(0.35f, 0.35f, 0.37f, 1.00f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.45f, 0.45f, 0.48f, 1.00f);
    c[ImGuiCol_ScrollbarGrabActive]  = ImVec4(0.55f, 0.55f, 0.58f, 1.00f);

    // Orange accent on interactive elements
    c[ImGuiCol_CheckMark]            = ImVec4(1.00f, 0.55f, 0.00f, 1.00f);
    c[ImGuiCol_SliderGrab]           = ImVec4(0.85f, 0.45f, 0.00f, 1.00f);
    c[ImGuiCol_SliderGrabActive]     = ImVec4(1.00f, 0.55f, 0.10f, 1.00f);

    // Buttons
    c[ImGuiCol_Button]               = ImVec4(0.22f, 0.22f, 0.24f, 1.00f);
    c[ImGuiCol_ButtonHovered]        = ImVec4(0.30f, 0.30f, 0.34f, 1.00f);
    c[ImGuiCol_ButtonActive]         = ImVec4(0.16f, 0.16f, 0.18f, 1.00f);

    // Headers (CollapsingHeader, Selectable)
    c[ImGuiCol_Header]               = ImVec4(0.18f, 0.18f, 0.20f, 1.00f);
    c[ImGuiCol_HeaderHovered]        = ImVec4(0.26f, 0.26f, 0.30f, 1.00f);
    c[ImGuiCol_HeaderActive]         = ImVec4(0.14f, 0.14f, 0.16f, 1.00f);

    // Separators
    c[ImGuiCol_Separator]            = ImVec4(0.08f, 0.08f, 0.09f, 1.00f);
    c[ImGuiCol_SeparatorHovered]     = ImVec4(0.85f, 0.45f, 0.00f, 0.80f);
    c[ImGuiCol_SeparatorActive]      = ImVec4(1.00f, 0.55f, 0.00f, 1.00f);

    // Resize grip
    c[ImGuiCol_ResizeGrip]           = ImVec4(0.85f, 0.45f, 0.00f, 0.25f);
    c[ImGuiCol_ResizeGripHovered]    = ImVec4(0.85f, 0.45f, 0.00f, 0.70f);
    c[ImGuiCol_ResizeGripActive]     = ImVec4(1.00f, 0.55f, 0.00f, 1.00f);

    // Tabs
    c[ImGuiCol_Tab]                  = ImVec4(0.13f, 0.13f, 0.14f, 1.00f);
    c[ImGuiCol_TabHovered]           = ImVec4(0.85f, 0.45f, 0.00f, 0.80f);
    c[ImGuiCol_TabActive]            = ImVec4(0.20f, 0.20f, 0.22f, 1.00f);
    c[ImGuiCol_TabUnfocused]         = ImVec4(0.13f, 0.13f, 0.14f, 1.00f);
    c[ImGuiCol_TabUnfocusedActive]   = ImVec4(0.18f, 0.18f, 0.20f, 1.00f);

    // Docking
    c[ImGuiCol_DockingPreview]       = ImVec4(0.85f, 0.45f, 0.00f, 0.60f);
    c[ImGuiCol_DockingEmptyBg]       = ImVec4(0.08f, 0.08f, 0.09f, 1.00f);

    // Text
    c[ImGuiCol_Text]                 = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
    c[ImGuiCol_TextDisabled]         = ImVec4(0.45f, 0.45f, 0.48f, 1.00f);

    // Nav highlight (keyboard nav)
    c[ImGuiCol_NavHighlight]         = ImVec4(0.85f, 0.45f, 0.00f, 1.00f);
  }

  void RayTracerUI::RefreshDirectory()
  {
    m_dirEntries.clear();

    std::filesystem::path cur(m_currentPath);
    if (cur.has_parent_path() && cur != cur.root_path())
    {
      FileEntry up;
      up.name        = "..";
      up.fullPath    = cur.parent_path().string();
      up.isDirectory = true;
      m_dirEntries.push_back(up);
    }

    try
    {
      for (const auto& entry : std::filesystem::directory_iterator(m_currentPath))
      {
        FileEntry fe;
        fe.name        = entry.path().filename().string();
        fe.fullPath    = entry.path().string();
        fe.isDirectory = entry.is_directory();

        auto ext = entry.path().extension().string();
        // lowercase compare
        std::string extL = ext;
        std::transform(extL.begin(), extL.end(), extL.begin(), ::tolower);

        if (fe.isDirectory ||
          extL == ".fbx"  || extL == ".obj"  ||
          extL == ".gltf" || extL == ".glb"  ||
          extL == ".dae"  || extL == ".3ds"  ||
          extL == ".ply"  || extL == ".stl"  ||
          extL == ".pmx")
        {
          m_dirEntries.push_back(fe);
        }
      }
    }
    catch (std::exception& e) { std::cerr << "ERROR" <<  e.what() << "\n"; }

    std::sort(m_dirEntries.begin(), m_dirEntries.end(),
      [](const FileEntry& a, const FileEntry& b)
      {
          if (a.name == "..") return true;
          if (b.name == "..") return false;
          if (a.isDirectory != b.isDirectory) return a.isDirectory > b.isDirectory;
          return a.name < b.name;
      });
  }

  static void Header(const char* label)
  {
    ImGui::Spacing();
    ImVec2 pos  = ImGui::GetCursorScreenPos();
    float  w    = ImGui::GetContentRegionAvail().x;
    float  h    = ImGui::GetTextLineHeight() + 6.0f;

    // Dark background strip
    ImGui::GetWindowDrawList()->AddRectFilled(
        pos, ImVec2(pos.x + w, pos.y + h),
        IM_COL32(28, 28, 28, 255), 2.0f);

    // Left orange accent bar
    ImGui::GetWindowDrawList()->AddRectFilled(
        pos, ImVec2(pos.x + 3.0f, pos.y + h),
        IM_COL32(255, 140, 0, 255), 1.0f);

    ImGui::SetCursorScreenPos(ImVec2(pos.x + 10.0f, pos.y + 3.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.85f, 0.85f, 0.85f, 1.0f));
    ImGui::TextUnformatted(label);
    ImGui::PopStyleColor();

    ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y + h + 4.0f));
  }

  static void PropLabel(const char* label, float colWidth = 130.0f)
  {
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.65f, 0.65f, 0.65f, 1.0f));
    ImGui::Text("%s", label);
    ImGui::PopStyleColor();
    ImGui::SameLine(colWidth);
    ImGui::SetNextItemWidth(-1);
  }

  static bool Toggle(const char* id, bool& value)
  {
    bool changed = false;
    ImVec2 pos  = ImGui::GetCursorScreenPos();
    float  w    = 36.0f, h = 18.0f, r = 9.0f;

    ImGui::InvisibleButton(id, ImVec2(w, h));
    if (ImGui::IsItemClicked()) { value = !value; changed = true; }

    ImU32 bgCol  = value ? IM_COL32(255, 140, 0, 220) : IM_COL32(60, 60, 60, 255);
    ImU32 dotCol = IM_COL32(240, 240, 240, 255);
    float dotX   = value ? pos.x + w - r : pos.x + r;

    ImGui::GetWindowDrawList()->AddRectFilled(pos, ImVec2(pos.x+w, pos.y+h), bgCol, r);
    ImGui::GetWindowDrawList()->AddCircleFilled(ImVec2(dotX, pos.y + r), r - 3.0f, dotCol);

    return changed;
  }

  static bool PrimaryButton(const char* label, ImVec2 size = ImVec2(-1, 0))
  {
    ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.85f, 0.45f, 0.0f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f,  0.55f, 0.1f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.65f, 0.35f, 0.0f, 1.0f));
    bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
  }

  static bool SecondaryButton(const char* label, ImVec2 size = ImVec2(-1, 0))
  {
    ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.22f, 0.22f, 0.24f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.32f, 0.32f, 0.36f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.16f, 0.16f, 0.18f, 1.0f));
    bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
  }

  static bool DangerButton(const char* label, ImVec2 size = ImVec2(-1, 0))
  {
    ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.55f, 0.12f, 0.12f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.70f, 0.18f, 0.18f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.40f, 0.08f, 0.08f, 1.0f));
    bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
  }

  static bool Section(const char* label, bool defaultOpen = true)
  {
    ImGuiTreeNodeFlags flags =
      ImGuiTreeNodeFlags_SpanFullWidth |
      ImGuiTreeNodeFlags_FramePadding  |
      (defaultOpen ? ImGuiTreeNodeFlags_DefaultOpen : 0);

    ImGui::PushStyleColor(ImGuiCol_Header,        ImVec4(0.18f, 0.18f, 0.20f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.24f, 0.24f, 0.28f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive,  ImVec4(0.14f, 0.14f, 0.16f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text,          ImVec4(0.95f, 0.95f, 0.95f, 1.0f));
    bool open = ImGui::TreeNodeEx(label, flags);
    ImGui::PopStyleColor(4);

    if (open) ImGui::Spacing();
    return open;
  }
  
  bool DrawMaterialControls(Material& material)
  {
    bool Dirty = false;
  
    Header("Colors");
    PropLabel("object color");
    Dirty |= ImGui::ColorEdit3("##col", &material.albedo.x);
    PropLabel("absorption color");
    Dirty |= ImGui::ColorEdit3("##abC", &material.absorptionColor.x);
    PropLabel("emission color");
    Dirty |= ImGui::ColorEdit3("##emission", &material.emissionAndPower.x);

    Header("Values");
    PropLabel("emissoin power");
    Dirty |= ImGui::DragFloat("##emi", &material.emissionAndPower.w, 0.01f);
    PropLabel("roughness");
    Dirty |= ImGui::DragFloat("##rou", &material.albedo.w, 0.01f, 0.0f, 1.0f);
    PropLabel("Density");
    Dirty |= ImGui::DragFloat("##ior", &material.ior, 0.01f, 0.0f, 100.0f);
    PropLabel("absorption Density");
    Dirty |= ImGui::DragFloat("##absor" , &material.absorptionDensity, 0.01f, 0.0f, 100.0f);
    PropLabel("transmission");
    Dirty |= ImGui::DragFloat("##tran", &material.transmission, 0.01f, 0.0f, 100.0f);
  
    return Dirty;
  }

  // =================================================================================================================== 
  // Overlay
  // ===================================================================================================================
  void RayTracerUI::Overlay(float dt, Application& app)
  {
    ImVec2 overlayPos = ImGui::GetItemRectMin();
    ImGui::SetNextWindowPos(ImVec2(overlayPos.x + 8.0f, overlayPos.y + 8.0f),
                            ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.50f);

    constexpr ImGuiWindowFlags kOverlay =
      ImGuiWindowFlags_NoDecoration       |
      ImGuiWindowFlags_NoDocking          |
      ImGuiWindowFlags_AlwaysAutoResize   |
      ImGuiWindowFlags_NoSavedSettings    |
      ImGuiWindowFlags_NoFocusOnAppearing |
      ImGuiWindowFlags_NoNav              |
      ImGuiWindowFlags_NoMove;

    if (ImGui::Begin("##vp_overlay", nullptr, kOverlay))
    {
      ImGui::SameLine(0, 6);
      ImGui::Text("%.2f FPS", m_LastFPS);
      ImGui::SameLine(0, 12);

      ImGui::SameLine(0, 6);
      ImGui::Text("%.2f ms", dt * 1000.0f);
      ImGui::SameLine(0, 12);

      ImGui::SameLine(0, 6);
      ImGui::Text("Frame Index %u", app.GetRenderer().GetFrameIndex());
      ImGui::SameLine(0, 12);
    }

    ImGui::End();
  }

  void RayTracerUI::OnAttach()
  {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

     io.ConfigViewportsNoAutoMerge  = false;
    io.ConfigViewportsNoDecoration = false;

    ApplyStyle();

    ImGuiStyle& style = ImGui::GetStyle();
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
      style.WindowRounding              = 0.0f;
      style.Colors[ImGuiCol_WindowBg].w = 1.0f;
    }

    io.Fonts->AddFontFromFileTTF("Reverie/Assets/Fonts/Inter/Inter-Regular.otf", 13.0f);
    io.Fonts->AddFontFromFileTTF("Reverie/Assets/Fonts/Inter/Inter-Bold.otf",    14.0f);

    Application& app = Application::GetApplication();
    GLFWwindow*  window = static_cast<GLFWwindow*>(app.GetWindow().GetNativeWindow());

    ImGui_ImplGlfw_InitForOpenGL(window, false);
    ImGui_ImplOpenGL3_Init("#version 450");
  }

  void RayTracerUI::OnDetach()
  {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
  }

  void RayTracerUI::DrawViewport(Application &app, float dt)
  {
    auto& render = app.GetRenderer();
    auto& scene  = app.GetScene();
    auto& camera = app.GetCamera();
    
    static_cast<void>(scene);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("viewport");
    ImGui::PopStyleVar();

    ImVec2   panelSize = ImGui::GetContentRegionAvail();
    uint32_t newW = std::max(static_cast<uint32_t>(panelSize.x), 1u);
    uint32_t newH = std::max(static_cast<uint32_t>(panelSize.y), 1u);

    if (newW != m_pendingWidth || newH != m_pendingHeight)
    {
      m_pendingWidth  = newW;
      m_pendingHeight = newH;
      m_resizeTimer   = 0.05f;
    }

    if (m_resizeTimer > 0.0f)
    {
      m_resizeTimer -= dt;
      if (m_resizeTimer <= 0.0f)
      {
        m_viewport_width  = m_pendingWidth;
        m_viewport_height = m_pendingHeight;
        
        render.Resize(m_viewport_width, m_viewport_height);
        render.ResetFrameIndex();
      }
    }

    bool viewportHovered = ImGui::IsWindowHovered();
    bool viewportFocused = ImGui::IsWindowFocused();

    if (viewportFocused)
      if (camera.ProcessKeys(dt))
        render.ResetFrameIndex();

    if (viewportHovered && camera.ProcessMouseMovement(ImGui::GetIO().MouseWheelH, -ImGui::GetIO().MouseWheel))
      render.ResetFrameIndex();

    render.Render(app.GetScene(), camera);

    ImTextureID texID = render.GetImage();
    ImGui::Image(texID,
                 ImVec2(static_cast<float>(m_viewport_width),
                        static_cast<float>(m_viewport_height)),
                 ImVec2(0, 0), ImVec2(1, 1));

    Overlay(dt, app);

    ImGui::End();
  }

  void RayTracerUI::DrawMenuBar(Application &app)
  {
    ImGui::BeginMainMenuBar();

     if(ImGui::BeginMenu("File"))
    {
      if(ImGui::MenuItem("Import", "Ctrl + I"))
      {
        m_showFileBrowser = true; 
      }

      ImGui::Separator();

      if(ImGui::MenuItem("Quit", " Ctrl + Q"))
      {
        app.WindowClose();
      }
      ImGui::EndMenu();
    }

    if(ImGui::BeginMenu("View"))
    {
      ImGui::MenuItem("1", nullptr, &m_1);
      ImGui::MenuItem("2", nullptr, &m_2);
      ImGui::MenuItem("3", nullptr, &m_3);
      ImGui::MenuItem("4", nullptr, &m_4);
      ImGui::MenuItem("5", nullptr, &m_5);
      ImGui::EndMenu();
    }

    if(ImGui::BeginMenu("Add"))
    {
      if(ImGui::MenuItem("Sphere"))
      {
        Sphere sphere;
        sphere.positionAndRadius = {0.0f, 0.0f, 0.0f, 1.0f};
        sphere.materialIndex     = 0;

        app.GetScene().spheres.push_back(sphere);
        app.GetRenderer().ResetFrameIndex();

      }

      ImGui::Separator();

      if(ImGui::MenuItem("Material"))
      {
        Material& Material         = app.GetScene().materials.emplace_back();
        Material.albedo            = {0.0f, 0.0f, 0.0f, 1.0f};
        Material.absorptionColor   = {0.0f, 0.0f, 0.0f, 0.0f};
        Material.emissionAndPower  = {0.0f, 0.0f, 0.0f, 0.0f};
        Material.ior               = 0.0f;
        Material.absorptionDensity = 0.0f;
        Material.transmission      = 0.0f;
      }

      ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();
  }

  void RayTracerUI::DrawContentBrowser(Application& app)
  {
    if(!m_showFileBrowser) return;

    auto& scene = app.GetScene();
    auto& render = app.GetRenderer();

    ImGuiIO& io = ImGui::GetIO();
    ImVec2 center(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f);
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(880, 560), ImGuiCond_Appearing);
    ImGui::SetNextWindowSizeConstraints(ImVec2(500, 360), ImVec2(1600, 1000));

    ImGuiWindowFlags browserFlags =
      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoDocking;

    if (!ImGui::Begin("Import Asset##browser", &m_showFileBrowser, browserFlags))
    { ImGui::End(); return; }

      // ---- Breadcrumb toolbar --------------------------------------------
      ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.09f, 0.09f, 0.10f, 1.0f));
      ImGui::BeginChild("##cb_top", ImVec2(0, 32), false, ImGuiWindowFlags_NoScrollbar);

      std::filesystem::path currrent(m_currentPath);
      std::vector<std::filesystem::path> crumbs;
      for (auto p = currrent; p != p.root_path(); p = p.parent_path())
          crumbs.push_back(p);
      crumbs.push_back(currrent.root_path());
      std::reverse(crumbs.begin(), crumbs.end());

      for (size_t i = 0; i < crumbs.size(); ++i)
      {
        std::string seg = (i == 0)
            ? crumbs[i].string()
            : crumbs[i].filename().string();
        if (seg.empty()) seg = "/";

        ImGui::SameLine(0, 2);
        ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.85f,0.45f,0.0f,0.20f));
        ImGui::PushStyleColor(ImGuiCol_Text,
          i + 1 == crumbs.size()
            ? ImVec4(1.0f, 0.6f, 0.1f, 1.0f)
            : ImVec4(0.6f, 0.6f, 0.6f, 1.0f));

        std::string bid = seg + "##crumb" + std::to_string(i);
        if (ImGui::SmallButton(bid.c_str()))
        {
          m_currentPath = crumbs[i].string();
          RefreshDirectory();
        }
        ImGui::PopStyleColor(3);

        if (i + 1 < crumbs.size())
        {
          ImGui::SameLine(0, 2);
          ImGui::TextDisabled("›");
        }
      }

      // Search on the right
      float searchW = 200.0f;
      ImGui::SameLine(ImGui::GetContentRegionAvail().x - searchW + 10);
      ImGui::SetNextItemWidth(searchW);
      ImGui::InputTextWithHint("##cb_search", "Search...",
                               m_searchBuffer, sizeof(m_searchBuffer));

      ImGui::EndChild();
      ImGui::PopStyleColor();
      ImGui::Separator();

      // ---- Sidebar + file grid split -------------------------------------
      float sideW = 150.0f;

      // Left sidebar — quick access
      ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.10f, 0.10f, 0.11f, 1.0f));
      ImGui::BeginChild("##cb_side", ImVec2(sideW, -50), false);

      Header("Favourites");

      auto QuickLink = [&](const char* icon, const char* label, std::string path)
      {
        if (!std::filesystem::exists(path)) return;
        std::string full = std::string(icon) + " " + label;
        if (ImGui::Selectable(full.c_str(), false, 0, ImVec2(sideW - 16, 0)))
        {
          m_currentPath = path;
          RefreshDirectory();
        }
      };

#ifdef _WIN32
      std::string home = getenv("USERPROFILE") ? getenv("USERPROFILE") : "C:\\";
      QuickLink("[D]", "Desktop",   home + "\\Desktop");
      QuickLink("[D]", "Documents", home + "\\Documents");
      QuickLink("[D]", "Downloads", home + "\\Downloads");
#else
      std::string home = getenv("HOME") ? getenv("HOME") : "/";
      QuickLink("[D]", "Home",      home);
      QuickLink("[D]", "Desktop",   home + "/Desktop");
      QuickLink("[D]", "Downloads", home + "/Downloads");
#endif
      QuickLink("[P]", "Project",   std::filesystem::current_path().string());

      Header("Formats");
      ImGui::TextDisabled("  .fbx");
      ImGui::TextDisabled("  .obj");
      ImGui::TextDisabled("  .gltf");
      ImGui::TextDisabled("  .glb");
      ImGui::TextDisabled("  .dae");
      ImGui::TextDisabled("  .3ds");
      ImGui::TextDisabled("  .ply");
      ImGui::TextDisabled("  .stl");

      ImGui::EndChild();
      ImGui::PopStyleColor();

      ImGui::SameLine();

      // File grid
      std::string searchStr(m_searchBuffer);
      std::transform(searchStr.begin(), searchStr.end(), searchStr.begin(), ::tolower);

      ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.12f, 0.12f, 0.13f, 1.0f));
      ImGui::BeginChild("##cb_grid", ImVec2(0, -50), false);

      const float cellW   = 88.0f;
      const float cellH   = 88.0f;
      const float gap     = 6.0f;
      float       gridW   = ImGui::GetContentRegionAvail().x;
      int         columns = std::max(1, (int)((gridW + gap) / (cellW + gap)));

      if (ImGui::BeginTable("##cb_table", columns, ImGuiTableFlags_NoPadOuterX | ImGuiTableFlags_NoPadInnerX))
      {
        for (auto& fe : m_dirEntries)
        {
          // Search filter
          if (!searchStr.empty())
          {
            std::string nl = fe.name;
            std::transform(nl.begin(), nl.end(), nl.begin(), ::tolower);
            if (nl.find(searchStr) == std::string::npos) continue;
          }

          ImGui::TableNextColumn();

          bool     isSelected = (fe.fullPath == m_selectedFile);
          ImVec2   cardPos    = ImGui::GetCursorScreenPos();
          ImDrawList* dl      = ImGui::GetWindowDrawList();

          // Card fill
          ImU32 bgCol = isSelected
              ? IM_COL32(100, 55, 0, 220)
              : (fe.isDirectory
                  ? IM_COL32(38, 38, 44, 220)
                  : IM_COL32(28, 28, 34, 220));

          dl->AddRectFilled(cardPos,
            ImVec2(cardPos.x + cellW, cardPos.y + cellH),
            bgCol, 4.0f);
                    
          if (isSelected)
            dl->AddRect(cardPos,
              ImVec2(cardPos.x + cellW, cardPos.y + cellH),
              IM_COL32(255, 140, 0, 255), 4.0f, 0, 2.0f);

          // Icon area (top 60px)
          ImVec2 iconCenter(cardPos.x + cellW * 0.5f, cardPos.y + 30.0f);

          if (fe.name == "..")
          {
            dl->AddTriangleFilled(
              ImVec2(iconCenter.x - 12, iconCenter.y + 6),
              ImVec2(iconCenter.x + 12, iconCenter.y + 6),
              ImVec2(iconCenter.x,      iconCenter.y - 10),
              IM_COL32(180, 180, 180, 200));
          }
          else if (fe.isDirectory)
          {
            // Folder icon
            dl->AddRectFilled(
              ImVec2(iconCenter.x - 14, iconCenter.y - 6),
              ImVec2(iconCenter.x + 14, iconCenter.y + 10),
              IM_COL32(210, 150, 50, 220), 2.0f);
            dl->AddRectFilled(
              ImVec2(iconCenter.x - 14, iconCenter.y - 12),
              ImVec2(iconCenter.x - 2,  iconCenter.y - 5),
              IM_COL32(210, 150, 50, 220), 2.0f);
          }
          else
          {
            // Mesh icon
            dl->AddRectFilled(
              ImVec2(iconCenter.x - 12, iconCenter.y - 10),
              ImVec2(iconCenter.x + 12, iconCenter.y + 10),
              IM_COL32(60, 100, 170, 220), 3.0f);
            // small triangle overlay
            dl->AddTriangle(
              ImVec2(iconCenter.x - 7, iconCenter.y + 5),
              ImVec2(iconCenter.x + 7, iconCenter.y + 5),
              ImVec2(iconCenter.x,     iconCenter.y - 5),
              IM_COL32(140, 200, 255, 200), 1.5f);
          }

          // File extension badge
          if (!fe.isDirectory && fe.name != "..")
          {
            auto ext = std::filesystem::path(fe.name).extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            dl->AddRectFilled(
              ImVec2(cardPos.x + 2, cardPos.y + cellH - 22),
              ImVec2(cardPos.x + cellW - 2, cardPos.y + cellH - 10),
              IM_COL32(20, 80, 160, 200), 2.0f);
            ImGui::SetCursorScreenPos(ImVec2(cardPos.x + 6, cardPos.y + cellH - 21));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.7f, 0.9f, 1.0f, 1.0f));
            ImGui::TextUnformatted(ext.c_str());
            ImGui::PopStyleColor();
          }

          // Truncated filename label below card
          std::string displayName = fe.name;
          if (displayName.size() > 12)
            displayName = displayName.substr(0, 10) + "..";

          ImGui::SetCursorScreenPos(ImVec2(cardPos.x + 2, cardPos.y + cellH + 2));
          ImGui::PushStyleColor(ImGuiCol_Text,
            isSelected
              ? ImVec4(1.0f, 0.65f, 0.1f, 1.0f)
              : ImVec4(0.80f, 0.80f, 0.80f, 1.0f));
          ImGui::PushTextWrapPos(cardPos.x + cellW);
          ImGui::TextUnformatted(displayName.c_str());
          ImGui::PopTextWrapPos();
          ImGui::PopStyleColor();

          // Invisible interaction button
          ImGui::SetCursorScreenPos(cardPos);
          ImGui::PushID(fe.fullPath.c_str());
          ImGui::InvisibleButton("##card", ImVec2(cellW, cellH + 16));

          if (ImGui::IsItemHovered())
          {
            dl->AddRect(cardPos,
                ImVec2(cardPos.x + cellW, cardPos.y + cellH),
                IM_COL32(255, 140, 0, 120), 4.0f, 0, 1.5f);
            ImGui::SetTooltip("%s", fe.name.c_str());
          }

          if (ImGui::IsItemClicked())
            m_selectedFile = fe.fullPath;

          if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(0))
          {
            if (fe.isDirectory)
            {
              m_currentPath = fe.fullPath;
              m_selectedFile.clear();
              RefreshDirectory();
            }
            else
            {
              strncpy(m_pathBuffer, fe.fullPath.c_str(), sizeof(m_pathBuffer) - 1);

              Entity e;
              e.name = "isaac";
              e.model->loadModel(m_selectedFile);
              e.localTriangles = e.model->GetTriangles();
              scene.entities.push_back(std::move(e));

              scene.RebuildTriangles();
              render.ResetFrameIndex();

              m_showFileBrowser = false; 
            }
          }

          ImGui::PopID();
          ImGui::SetCursorScreenPos(ImVec2(cardPos.x, cardPos.y + cellH + 20));
          ImGui::Dummy(ImVec2(cellW, gap));
        }

        ImGui::EndTable();
      }

      ImGui::EndChild();
      ImGui::PopStyleColor();
      ImGui::Separator();

      // ---- Bottom bar ---------------------------------------------------
      ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.09f, 0.09f, 0.10f, 1.0f));
      ImGui::BeginChild("##cb_bottom", ImVec2(0, 36), false, ImGuiWindowFlags_NoScrollbar);

      float btnW = 90.0f;
      ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - btnW * 2 - 20);

      char dispBuf[512] = {};
      strncpy(dispBuf, m_selectedFile.c_str(),
              std::min(m_selectedFile.size(), sizeof(dispBuf) - 1));
      ImGui::InputText("##selpath", dispBuf, sizeof(dispBuf),
                       ImGuiInputTextFlags_ReadOnly);

      ImGui::SameLine();

      bool canImport = !m_selectedFile.empty() &&
                       !std::filesystem::is_directory(m_selectedFile);

      if (!canImport) ImGui::BeginDisabled();
      if (PrimaryButton("Import", ImVec2(btnW, 0)))
      {
        Entity e;
        e.name = "isaac";
        e.model->loadModel(m_selectedFile);
        e.localTriangles = e.model->GetTriangles();
        scene.entities.push_back(std::move(e));

        scene.RebuildTriangles();
        render.ResetFrameIndex();

        m_showFileBrowser = false;
      }
      if (!canImport) ImGui::EndDisabled();

      ImGui::SameLine();
      if (SecondaryButton("Cancel", ImVec2(btnW, 0)))
        m_showFileBrowser = false;

    ImGui::EndChild();
    ImGui::PopStyleColor();

    ImGui::End();
  }
 
  void RayTracerUI::Draw1(Application &app)
  {
    if(!m_1) return;

    auto& scene = app.GetScene();

    ImGui::Begin("1", &m_1);

    for(size_t i = 0; i < scene.spheres.size(); ++i)
    {
      char buf[64];
      snprintf(buf, sizeof(buf), " Sphere %zu", i + 1);
      bool selected = (m_selectedSphereIndex == static_cast<int>(i));
      if (ImGui::Selectable(buf, selected))
      {
        m_selectedSphereIndex = static_cast<int>(i);
        m_1 = true;
      }
    } 

    ImGui::Spacing();

    for(size_t i = 0; i < scene.materials.size(); ++i)
    {
      char buf[64];
      snprintf(buf, sizeof(buf), " Materials %zu", i + 1);
      bool selected = (m_selectedMaterialIndex == static_cast<int>(i));
      if (ImGui::Selectable(buf, selected))
      {
        m_selectedMaterialIndex = static_cast<int>(i);
        m_1 = true;
      }
    }  

    ImGui::Spacing();

    for(size_t i = 0; i < scene.entities.size(); i++)
    {
      char buf[64];
      snprintf(buf, sizeof(buf), " entity %zu", i + 1);
      bool selected = (m_selectedEntityIndex == static_cast<int>(i));
      if (ImGui::Selectable(buf, selected))
      {
        m_selectedEntityIndex = static_cast<int>(i);
        m_1 = true;
      }
    }

    ImGui::End();
  }

  void RayTracerUI::Draw2(Application &app)
  {
    if(!m_2) return;
    auto& render = app.GetRenderer();
    auto& scene  = app.GetScene();

    bool Dirty = false;

    ImGui::Begin("2", &m_2);

    if(Section("Enviroment", false))
    {
      Header("Sky");
      PropLabel("sky color");
      Dirty |= ImGui::ColorEdit3("##sky", &scene.SkyColor.x);

      ImGui::TreePop();
    }

    if(m_selectedSphereIndex >=0)
    {
      Header("Sphere");

      if(Section("Sphere Controls", false))
      {
        PropLabel("X / Y / Z");
        Dirty |= ImGui::DragFloat3("##pos", &scene.spheres[m_selectedSphereIndex].positionAndRadius.x, 0.01f);

        PropLabel("radius");
        Dirty |= ImGui::DragFloat("##rad", &scene.spheres[m_selectedSphereIndex].positionAndRadius.w, 0.01f);

        Header("Material Index");
        PropLabel("index");
        Dirty |= ImGui::SliderInt("##mat", &scene.spheres[m_selectedSphereIndex].materialIndex, 0, scene.materials.size() - 1);

        ImGui::TreePop();
      }
    }

    if(m_selectedMaterialIndex >= 0)
    {
      Header("Materials");

      if(Section("Materials", false))
      {
        if(DrawMaterialControls(scene.materials[m_selectedMaterialIndex]))
          render.ResetFrameIndex();

        ImGui::TreePop();
      }
    }

    if (m_selectedEntityIndex >= 0)
    {
      auto& e = scene.entities[m_selectedEntityIndex];
      bool xformDirty = false;

      Header("Entity");

      if (Section("Transform", false))
      {
        Header("Location");
        PropLabel("X / Y / Z");
        xformDirty |= ImGui::DragFloat3("##pos", &e.position.x, 0.1f, -10000.0f, 10000.0f, "%.2f");

        Header("Rotation");
        PropLabel("Pitch / Yaw / Roll");
        xformDirty |= ImGui::DragFloat3("##rot", &e.rotation.x, 0.5f, -360.0f, 360.0f, "%.1f°");

        Header("Scale");
        PropLabel("X / Y / Z");
        if (e.uniformScale)
        {
          if (ImGui::DragFloat("##sclu", &e.scale.x, 0.01f, 0.001f, 100.0f, "%.3f"))
          {
            e.scale.y = e.scale.z = e.scale.x;
            xformDirty = true;
          }
        }
        else
        {
          xformDirty |= ImGui::DragFloat3("##sclxyz", &e.scale.x, 0.01f, 0.001f, 100.0f, "%.3f");
        }

        ImGui::Spacing();
        PropLabel("Uniform Scale");
        Toggle("##uniform_scale", e.uniformScale);

        if (SecondaryButton("Reset Transform", ImVec2(-1, 0)))
        {
          e.position = {0.0f, 0.0f, 0.0f};
          e.rotation = {0.0f, 0.0f, 0.0f};
          e.scale    = {1.0f, 1.0f, 1.0f};
          xformDirty = true;
        }

        Header("Material Index");
        PropLabel("index");
        xformDirty |= ImGui::SliderInt("##index", &e.materialIndex, 0, scene.materials.size() - 1);

        float toRad = 3.14159265f / 180.0f;
        Math::mat4 T  = Math::mat4::Translate(e.position.x, e.position.y, e.position.z);
        Math::mat4 Rx = Math::mat4::Rotate(e.rotation.x * toRad, {1,0,0});
        Math::mat4 Ry = Math::mat4::Rotate(e.rotation.y * toRad, {0,1,0});
        Math::mat4 Rz = Math::mat4::Rotate(e.rotation.z * toRad, {0,0,1});
        Math::mat4 S  = Math::mat4::Scale(e.scale.x, e.scale.y, e.scale.z);
        e.transform   = T * Ry * Rx * Rz * S;

        ImGui::TreePop();
      }

      if (xformDirty)
      {
        scene.RebuildTriangles();
        render.ResetFrameIndex();
      }
    } 
    
    if (Dirty) render.ResetFrameIndex();
    
    ImGui::End();
  }

  void RayTracerUI::Draw3(Application &app)
  {
    if(!m_3) return;
    ImGui::Begin("3", &m_3);
    ImGui::End();
  }


  void RayTracerUI::OnUpdate(float dt)
  {
    auto& app    = Application::GetApplication();
    auto& window = app.GetWindow();

    // Smooth FPS over ~30 frames
      m_FPSAccum   += 1.0f / dt;
      m_FPSFrames++;
      if (m_FPSFrames >= 30)
      {
        m_LastFPS    = m_FPSAccum / (float)m_FPSFrames;
        m_FPSAccum   = 0.0f;
        m_FPSFrames  = 0;
      }

    ImGuiIO& io    = ImGui::GetIO();
    io.DisplaySize = ImVec2(static_cast<float>(window.GetWidth()),
                            static_cast<float>(window.GetHeight()));

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // ── Full-screen dockspace ─────────────────────────────────────────────
    constexpr ImGuiWindowFlags kDockFlags =
      ImGuiWindowFlags_NoDocking             |
      ImGuiWindowFlags_NoTitleBar            |
      ImGuiWindowFlags_NoCollapse            |
      ImGuiWindowFlags_NoResize              |
      ImGuiWindowFlags_NoMove                |
      ImGuiWindowFlags_NoBringToFrontOnFocus |
      ImGuiWindowFlags_NoNavFocus            |
      ImGuiWindowFlags_NoBackground;

    ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(vp->WorkPos);
    ImGui::SetNextWindowSize(vp->WorkSize);
    ImGui::SetNextWindowViewport(vp->ID);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,   0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,    ImVec2(0, 0));
    ImGui::Begin("##DS_Root", nullptr, kDockFlags);
    ImGui::PopStyleVar(3);

    ImGuiID dsID = ImGui::GetID("MainDockSpace");
    ImGui::DockSpace(dsID, ImVec2(0, 0), ImGuiDockNodeFlags_PassthruCentralNode);

    static int initFrames = 0;
    if (initFrames < 5 && ++initFrames == 5)
    {
      ImGui::DockBuilderRemoveNode(dsID);
      ImGui::DockBuilderAddNode(dsID, ImGuiDockNodeFlags_DockSpace);
      ImGui::DockBuilderSetNodeSize(dsID, vp->WorkSize);

      ImGuiID main = dsID;
      ImGuiID left, right, bottom;
      left   = ImGui::DockBuilderSplitNode(main, ImGuiDir_Left,  0.28f, nullptr, &main);
      right  = ImGui::DockBuilderSplitNode(main, ImGuiDir_Right, 0.37f, nullptr, &main);
      bottom = ImGui::DockBuilderSplitNode(main, ImGuiDir_Down,  0.25f, nullptr, &main);

      ImGui::DockBuilderDockWindow("viewport", main);
      ImGui::DockBuilderDockWindow("1", left);
      ImGui::DockBuilderDockWindow("2", right);
      ImGui::DockBuilderDockWindow("3", bottom);
      ImGui::DockBuilderFinish(dsID);
    }

    ImGui::End(); // dockspace root

    DrawMenuBar(app);
    DrawViewport(app, dt);
    Draw1(app);
    Draw2(app);
    Draw3(app);;
    DrawContentBrowser(app);

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
      GLFWwindow* backup = glfwGetCurrentContext();
      ImGui::UpdatePlatformWindows();
      ImGui::RenderPlatformWindowsDefault();
      glfwMakeContextCurrent(backup);
    }
  }

  void RayTracerUI::OnEvent(Event& event)
  {
    EventDispatcher d(event);
    d.Dispatch<MouseButtonPressedEvent>  (BIND_EVENT(RayTracerUI::OnMousePressedEvent));
    d.Dispatch<MouseButtonReleasedEvent> (BIND_EVENT(RayTracerUI::OnMouseReleasedEvent));
    d.Dispatch<MouseMovedEvent>          (BIND_EVENT(RayTracerUI::OnMouseMovededEvent));
    d.Dispatch<KeyPressedEvent>          (BIND_EVENT(RayTracerUI::OnKeyPressEvent));
    d.Dispatch<KeyReleasedEvent>         (BIND_EVENT(RayTracerUI::OnKeyReleaseEvent));
    d.Dispatch<WindowResizeEvent>        (BIND_EVENT(RayTracerUI::OnWindowResize));
    d.Dispatch<MouseScrolledEvent>       (BIND_EVENT(RayTracerUI::OnMouseScrolledEvent));
  } 

  bool RayTracerUI::OnMousePressedEvent(MouseButtonPressedEvent& event)
  {
    int b = event.GetMouseButton();
    if (b >= 0 && b < 5) ImGui::GetIO().AddMouseButtonEvent(b, true);
    return false;
  }

  bool RayTracerUI::OnMouseReleasedEvent(MouseButtonReleasedEvent& event)
  {
    int b = event.GetMouseButton();
    if (b >= 0 && b < 5) ImGui::GetIO().AddMouseButtonEvent(b, false);
    return false;
  }

  bool RayTracerUI::OnMouseMovededEvent(MouseMovedEvent& event)
  {
    ImGui::GetIO().AddMousePosEvent(
      static_cast<float>(event.GetX()),
      static_cast<float>(event.GetY()));
    return false;
  }

  bool RayTracerUI::OnMouseScrolledEvent(MouseScrolledEvent& event)
  {
    ImGui::GetIO().AddMouseWheelEvent(
      static_cast<float>(event.GetXOffset()),
      static_cast<float>(event.GetYOffset()));
    return false;
  }

  bool RayTracerUI::OnKeyPressEvent(KeyPressedEvent& event)
  {
    ImGuiIO& io  = ImGui::GetIO();
    ImGuiKey key = ToImguiKey(event.GetKeyCode());
    if (key != ImGuiKey_None) io.AddKeyEvent(key, true);
    int code = event.GetKeyCode();
    if (code >= 32 && code <= 126)
      io.AddInputCharacter(static_cast<unsigned int>(code));
  }

  bool RayTracerUI::OnKeyReleaseEvent(KeyReleasedEvent& event)
  {
    ImGuiKey key = ToImguiKey(event.GetKeyCode());
    if (key != ImGuiKey_None) ImGui::GetIO().AddKeyEvent(key, false);
  }

  bool RayTracerUI::OnWindowResize(WindowResizeEvent& event)
  {
    ImGui::GetIO().DisplaySize = ImVec2(
      static_cast<float>(event.GetWidth()),
      static_cast<float>(event.GetHeight()));
    return false;
  }
}