#pragma once

#include "Math/Math.hpp"
#include "Shader/Shader.hpp"
#include <vector>

#define MAX_BONE_INFLUENCE 4

struct  Vertex
{
  Math::vec3<float> position;
  Math::vec3<float> normal;
  
  Math::vec2<float> texCoords; 

  Math::vec3<float> tangent;
  Math::vec3<float> bitangent;

  int boneIDs[MAX_BONE_INFLUENCE];
  float boneWeights[MAX_BONE_INFLUENCE];
};

struct MeshTexture 
{
  unsigned int ID;
  std::string type;
  std::string path;
};

namespace Reverie
{
  class Mesh
  {
  public:
    virtual ~Mesh() = default;
    virtual void Draw(Shader& shader) = 0;
    virtual void ProcessMesh() = 0;
  };
}