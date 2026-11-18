#include "Renderer3D.hpp"
#include "Model/Model.hpp"

namespace Reverie
{
  void Renderer3D::SetDevice(Device* device)
  {
    if(m_device != nullptr) return;
    m_device = device;

    m_shader = device->CreateShader(
      "Reverie/Assets/Shaders/VertexShader.vert",          
      "Reverie/Assets/Shaders/FragmentShader.frag"
    );
    
    m_renderCommand = device->CreateRenderCommand();
    m_framebuffer   = device->CreateFramebuffer(1, 1);
  }

  void Renderer3D::Resize(uint32_t width, uint32_t height)
  {
    if(width == 0 || height == 0) return;
    if(m_width == width && m_height == height) return;
 
    m_width = width;
    m_height = height;
    
    m_framebuffer->Resize(width, height);
    m_renderCommand->Resize(width, height);
  }

  void Renderer3D::SetUniforms()
  {
    float aspect = (float)m_width / (float)m_height;

    m_view       = m_camera.GetViewMatrix();
    m_projection = m_camera.GetProjectionMatrix(aspect, 0.1f, 1000.0f);

    m_shader->SetMat4("u_view",       m_view);
    m_shader->SetMat4("u_projection", m_projection);

    m_shader->SetFloat3("objectColor", {0.00f, 0.50f, 1.00f});
    m_shader->SetFloat3("lightColor" , {1.00f, 1.00f, 1.00f});
  }
  
  void Renderer3D::Render(const Scene &scene, const Camera &camera)
  {
    m_camera = camera;
    
    m_framebuffer->Bind();

    m_renderCommand->Clear();
    m_renderCommand->SetClearColor(m_color);
    
    m_shader->Us();
      SetUniforms();
    
    for(auto& e : scene.entities)
    {
      m_shader->SetMat4("u_model", e.transform);
      e.model->Draw(*m_shader);
    }
   
    m_shader->Unbind();
    m_framebuffer->Unbind();
  }

  TextureID Renderer3D::GetImage() const
  {
    return (TextureID)m_framebuffer->GetColorAttachment();
  }
}