#pragma once

#include "RHI/Mesh.hpp"

namespace Reverie
{
  class GLMesh : public Mesh
  {
  private:
    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<MeshTexture> texture;
  
  public:
    GLMesh(const std::vector<Vertex> vertices,
           const std::vector<unsigned int> Indices,
           const std::vector<MeshTexture> texture);
    void Draw(Shader& shader) override;
    void ProcessMesh() override;
  };
}