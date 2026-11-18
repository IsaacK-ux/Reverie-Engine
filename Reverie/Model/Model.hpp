#pragma once

#include "RHI/Mesh.hpp"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <unordered_map>
#include <memory>
#include <string>
#include <vector>
#include <stack>

namespace Reverie
{
  struct Triangle
  {
    Math::vec4<float> v0, v1, v2;
    Math::vec4<float> n0, n1, n2;
  };

  class Model
  {
  public:
    struct BoneInfo
    {
      int id  = -1;
      Math::mat4 offset; // inverse bind-pose matrix
    };

    void loadModel(const std::string& path);
    void Draw(Shader& shader);

    const aiScene*  GetAiScene()   const { return m_aiScene;   }
    const aiNode*   GetRootNode()  const { return m_rootNode;  }

    const std::unordered_map<std::string, int>& GetBoneMap()   const { return m_boneMapping; }
    const std::vector<BoneInfo>&                GetBoneInfo()  const { return m_boneInfo;    }
    int                                         GetBoneCount() const { return m_boneCounter; }

    //=======================================================================================
    // Ray Tracer 
    //=======================================================================================    
    std::vector<Triangle>                       GetTriangles() const { return m_triangle;    }

  private:
    void processNode(aiNode* node, const aiScene* scene);
    std::unique_ptr<Mesh> processMesh(aiMesh* mesh, const aiScene* scene);
    std::vector<MeshTexture> loadMaterialTextures(aiMaterial*        material,
                                                   aiTextureType      type,
                                                   const std::string& typeName);
    void addBoneData(Vertex& vertex, int boneID, float weight);

    static Math::mat4 convertAiMatrix(const aiMatrix4x4& m);

    Assimp::Importer  m_importer;
    const aiScene*    m_aiScene  = nullptr;
    const aiNode*     m_rootNode = nullptr;

    // Rasterizer meshes
    std::vector<std::unique_ptr<Mesh>> m_meshes;
    std::vector<MeshTexture>           m_texturesLoaded; // cache to avoid duplicate loads
    std::string                        m_directory;

    // Bone registry
    std::unordered_map<std::string, int> m_boneMapping;
    std::vector<BoneInfo>                m_boneInfo;
    int                                  m_boneCounter = 0;

    //=======================================================================================
    // Ray Tracer 
    //=======================================================================================
    std::vector<Triangle> m_triangle;

    // ======================================================================================
    // Ray Tracer helpers
    // ======================================================================================
    void extractTriangles(const aiScene* aiScene);
    Math::mat4 normalMatrix(const Math::mat4& m);
    static Math::vec3<float> transformPoint(const Math::mat4& m, Math::vec3<float> v);
    static Math::vec3<float> transformNormal(const Math::mat4& normalMat, Math::vec3<float> n);

  };
}