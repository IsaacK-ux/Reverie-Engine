#include "Model.hpp"

#include "image_loading/stb_image.h"
#include "RHI/OpenGL/GLMesh.hpp"
#include "Vender/GL/glew.h"

#include <cmath>
#include <cstring>
#include <iostream>
#include <algorithm>

namespace Reverie
{
  // ===========================================================================
  //  Internal helpers — file-local, not members
  // ===========================================================================
  static unsigned int TextureFromFile(const char* path, const std::string& directory)
  {
    std::string filename = path;
    std::replace(filename.begin(), filename.end(), '\\', '/');
    if (!directory.empty())
      filename = directory + '/' + filename;

    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char* data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);

    if (data)
    {
      GLenum format = GL_RGB;
      if      (nrComponents == 1) format = GL_RED;
      else if (nrComponents == 3) format = GL_RGB;
      else if (nrComponents == 4) format = GL_RGBA;

      glBindTexture(GL_TEXTURE_2D, textureID);
      glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0,
                   format, GL_UNSIGNED_BYTE, data);
      glGenerateMipmap(GL_TEXTURE_2D);

      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,     GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,     GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

      stbi_image_free(data);
    }
    else
    {
      std::cerr << "[TextureFromFile] Failed to load: " << filename << "\n";
    }

    return textureID;
  }

  Math::mat4 Model::convertAiMatrix(const aiMatrix4x4& m)
  {
    Math::mat4 r;
    r(0,0)=m.a1; r(0,1)=m.a2; r(0,2)=m.a3; r(0,3)=m.a4;
    r(1,0)=m.b1; r(1,1)=m.b2; r(1,2)=m.b3; r(1,3)=m.b4;
    r(2,0)=m.c1; r(2,1)=m.c2; r(2,2)=m.c3; r(2,3)=m.c4;
    r(3,0)=m.d1; r(3,1)=m.d2; r(3,2)=m.d3; r(3,3)=m.d4;
    return r;
  }
  
  // Inverse-transpose of the upper 3×3 via closed-form adjugate.
  // This is correct for normals under non-uniform scale; falls back to
  // identity if the matrix is degenerate (zero scale on any axis).
  Math::mat4 Model::normalMatrix(const Math::mat4& m)
  {
    float a = m(0,0), b = m(0,1), c = m(0,2);
    float d = m(1,0), e = m(1,1), f = m(1,2);
    float g = m(2,0), h = m(2,1), k = m(2,2);

    float det = a*(e*k - f*h) - b*(d*k - f*g) + c*(d*h - e*g);

    Math::mat4 inv;
    if (std::abs(det) > 1e-8f)
    {
        float id = 1.0f / det;
        // We want M^{-T}, i.e. the transpose of the inverse.
        // Row i of M^{-T} = column i of M^{-1} = cofactor row i / det.
        inv(0,0) = (e*k - f*h) * id;
        inv(0,1) = (f*g - d*k) * id;
        inv(0,2) = (d*h - e*g) * id;
        inv(1,0) = (c*h - b*k) * id;
        inv(1,1) = (a*k - c*g) * id;
        inv(1,2) = (b*g - a*h) * id;
        inv(2,0) = (b*f - c*e) * id;
        inv(2,1) = (c*d - a*f) * id;
        inv(2,2) = (a*e - b*d) * id;
    }
    else
    {
        // Degenerate — fall back to identity so normals aren't zeroed
        inv(0,0) = inv(1,1) = inv(2,2) = 1.0f;
    }
    return inv;
  }

  Math::vec3<float> Model::transformPoint(const Math::mat4& m, Math::vec3<float> v)
  {
    return {
      m(0,0)*v.x + m(0,1)*v.y + m(0,2)*v.z + m(0,3),
      m(1,0)*v.x + m(1,1)*v.y + m(1,2)*v.z + m(1,3),
      m(2,0)*v.x + m(2,1)*v.y + m(2,2)*v.z + m(2,3)
    };
  }

  // normalMat must be the result of normalMatrix(trs).
  Math::vec3<float> Model::transformNormal(const Math::mat4& normalMat, Math::vec3<float> n)
  {
    float x = normalMat(0,0)*n.x + normalMat(0,1)*n.y + normalMat(0,2)*n.z;
    float y = normalMat(1,0)*n.x + normalMat(1,1)*n.y + normalMat(1,2)*n.z;
    float z = normalMat(2,0)*n.x + normalMat(2,1)*n.y + normalMat(2,2)*n.z;
    float len = std::sqrt(x*x + y*y + z*z);
    if (len > 1e-6f) { x /= len; y /= len; z /= len; }
    return {x, y, z};
  }

  void Model::loadModel(const std::string& path)
  {
    m_aiScene = m_importer.ReadFile(
      path,
      aiProcess_Triangulate           | 
      aiProcess_FlipUVs               |   
      aiProcess_CalcTangentSpace      |  
      aiProcess_GenSmoothNormals      | 
      aiProcess_JoinIdenticalVertices |
      aiProcess_LimitBoneWeights          
    );

    if (!m_aiScene || !m_aiScene->HasMeshes() || !m_aiScene->mRootNode)
    {
      std::cerr << "[Model::Load] Assimp failed on '" << path
                << "': " << m_importer.GetErrorString() << "\n";
      return;
    }

    m_rootNode = m_aiScene->mRootNode;

    size_t lastSlash = path.find_last_of("/\\");
    m_directory = (lastSlash == std::string::npos) ? "" : path.substr(0, lastSlash);

    processNode(m_aiScene->mRootNode, m_aiScene);
    extractTriangles(m_aiScene);
  }

  void Model::Draw(Shader& shader)
  {
    for (auto& mesh : m_meshes)
      mesh->Draw(shader);
  }

  void Model::extractTriangles(const aiScene* aiScene)
  {
    Math::mat4 rootTRS = Math::mat4();

    using Entry = std::pair<aiNode*, Math::mat4>;
    std::stack<Entry> stack;
    stack.push({ aiScene->mRootNode, rootTRS });

    while (!stack.empty())
    {
      auto [node, parentTRS] = stack.top();
      stack.pop();

      // Accumulate this node's own transform
      Math::mat4 localTRS = parentTRS * convertAiMatrix(node->mTransformation);

      for (unsigned int mi = 0; mi < node->mNumMeshes; ++mi)
      {
        aiMesh* mesh = aiScene->mMeshes[node->mMeshes[mi]];

        // Skip meshes with no geometry
        if (!mesh->mVertices || !mesh->mFaces)
          continue;

        // Warn and skip if normals are missing — shouldn't happen
        // because we request aiProcess_GenSmoothNormals, but guard anyway.
        if (!mesh->mNormals)
        {
            std::cerr << "[Model] Mesh '" << mesh->mName.C_Str()
                      << "' has no normals — skipping.\n";
            continue;
        }

        for (unsigned int fi = 0; fi < mesh->mNumFaces; ++fi)
        {
          const aiFace& face = mesh->mFaces[fi];
          if (face.mNumIndices != 3) continue; // non-triangle (shouldn't occur with aiProcess_Triangulate)

          // In the lambda inside extractTriangles — change rootTRS to localTRS:
          auto toPos = [&](unsigned int idx) -> Math::vec3<float>
          {
            const aiVector3D& v = mesh->mVertices[idx];
            return transformPoint(localTRS, {v.x, v.y, v.z}); // was rootTRS
          };

          auto toNorm = [&](unsigned int idx) -> Math::vec3<float>
          {
            const aiVector3D& n = mesh->mNormals[idx];
            return transformNormal(localTRS, {n.x, n.y, n.z}); // was rootTRS
          };

          auto p0 = toPos(face.mIndices[0]);
          auto p1 = toPos(face.mIndices[1]);
          auto p2 = toPos(face.mIndices[2]);
          auto n0 = toNorm(face.mIndices[0]);
          auto n1 = toNorm(face.mIndices[1]);
          auto n2 = toNorm(face.mIndices[2]);

          // v0.w stores the material index (bit-cast to float)
          Triangle triangle;
          triangle.v0 = {p0.x, p0.y, p0.z, 0.0f};
          triangle.v1 = {p1.x, p1.y, p1.z, 0.0f};
          triangle.v2 = {p2.x, p2.y, p2.z, 0.0f};
          triangle.n0 = {n0.x, n0.y, n0.z, 0.0f};
          triangle.n1 = {n1.x, n1.y, n1.z, 0.0f};
          triangle.n2 = {n2.x, n2.y, n2.z, 0.0f};

          m_triangle.push_back(triangle);
        }
      }

      // Push children
      for (unsigned int ci = 0; ci < node->mNumChildren; ++ci)
        stack.push({ node->mChildren[ci], localTRS });
    }
  }

  void Model::processNode(aiNode* node, const aiScene* scene)
  {
    std::stack<aiNode*> stack;
    stack.push(node);

    while (!stack.empty())
    {
      aiNode* current = stack.top();
      stack.pop();

      for (unsigned int i = 0; i < current->mNumMeshes; ++i)
      {
        aiMesh* mesh = scene->mMeshes[current->mMeshes[i]];
        m_meshes.push_back(processMesh(mesh, scene));
      }

      for (unsigned int i = 0; i < current->mNumChildren; ++i)
        stack.push(current->mChildren[i]);
    }
  }

  std::unique_ptr<Mesh> Model::processMesh(aiMesh* mesh, const aiScene* scene)
  {
    std::vector<Vertex>       vertices(mesh->mNumVertices);
    std::vector<unsigned int> indices;
    std::vector<MeshTexture>  textures;

    // Initialise bone slots to "empty"
    for (auto& v : vertices)
    {
      for (int i = 0; i < MAX_BONE_INFLUENCE; ++i)
      {
        v.boneIDs    [i] = -1;
        v.boneWeights[i] =  0.0f;
      }
    }

    // ---- Positions / Normals / UVs / Tangents ---------------------------
    for (unsigned int i = 0; i < mesh->mNumVertices; ++i)
    {
      Vertex& vertex = vertices[i];

      vertex.position = { mesh->mVertices[i].x,
                          mesh->mVertices[i].y,
                          mesh->mVertices[i].z };

      if (mesh->HasNormals())
        vertex.normal = { mesh->mNormals[i].x,
                          mesh->mNormals[i].y,
                          mesh->mNormals[i].z };

      if (mesh->HasTangentsAndBitangents())
      {
        vertex.tangent   = { mesh->mTangents  [i].x,
                             mesh->mTangents  [i].y,
                             mesh->mTangents  [i].z };
        vertex.bitangent = { mesh->mBitangents[i].x,
                             mesh->mBitangents[i].y,
                             mesh->mBitangents[i].z };
      }

      vertex.texCoords = mesh->mTextureCoords[0]
        ? Math::vec2{ mesh->mTextureCoords[0][i].x,
                      mesh->mTextureCoords[0][i].y }
        : Math::vec2{ 0.0f, 0.0f };
    }

    // ---- Bone weights ---------------------------------------------------
    if (mesh->HasBones())
    {
      for (unsigned int b = 0; b < mesh->mNumBones; ++b)
      {
        aiBone*     bone   = mesh->mBones[b];
        std::string name   = bone->mName.C_Str();
        int         boneID = -1;

        auto it = m_boneMapping.find(name);
        if (it == m_boneMapping.end())
        {
          boneID = m_boneCounter++;
          m_boneMapping[name] = boneID;

          BoneInfo bi;
          bi.id     = boneID;
          bi.offset = convertAiMatrix(bone->mOffsetMatrix);
          m_boneInfo.push_back(bi);
        }
        else
        {
          boneID = it->second;
        }

        for (unsigned int w = 0; w < bone->mNumWeights; ++w)
        {
          unsigned int vertID = bone->mWeights[w].mVertexId;
          float        weight = bone->mWeights[w].mWeight;
          if (vertID < vertices.size())
            addBoneData(vertices[vertID], boneID, weight);
        }
      }
    }

    // ---- Normalise bone weights -----------------------------------------
    for (auto& v : vertices)
    {
      float total = 0.0f;
      for (int i = 0; i < MAX_BONE_INFLUENCE; ++i)
        total += v.boneWeights[i];

      if (total < 1e-6f)
      {
        // No bone influence — bind to root with full weight
        v.boneIDs    [0] = 0;
        v.boneWeights[0] = 1.0f;
      }
      else
      {
        for (int i = 0; i < MAX_BONE_INFLUENCE; ++i)
          v.boneWeights[i] /= total;
      }
    }

    // ---- Indices --------------------------------------------------------
    indices.reserve(mesh->mNumFaces * 3);
    for (unsigned int i = 0; i < mesh->mNumFaces; ++i)
    {
      const aiFace& face = mesh->mFaces[i];
      for (unsigned int j = 0; j < face.mNumIndices; ++j)
        indices.push_back(face.mIndices[j]);
    }

    // ---- Textures -------------------------------------------------------
    if (mesh->mMaterialIndex < scene->mNumMaterials)
    {
      aiMaterial* mat = scene->mMaterials[mesh->mMaterialIndex];

      auto diffuse  = loadMaterialTextures(mat, aiTextureType_DIFFUSE,  "texture_diffuse" );
      auto specular = loadMaterialTextures(mat, aiTextureType_SPECULAR, "texture_specular");
      auto normal   = loadMaterialTextures(mat, aiTextureType_NORMALS,  "texture_normal"  );
      auto emission = loadMaterialTextures(mat, aiTextureType_EMISSIVE, "texture_emission");

      textures.reserve(diffuse.size() + specular.size() +
                       normal.size()  + emission.size());

      auto append = [&](std::vector<MeshTexture>& src) 
      {
        textures.insert(textures.end(),
                        std::make_move_iterator(src.begin()),
                        std::make_move_iterator(src.end()));
      };

      append(diffuse );
      append(specular);
      append(normal  );
      append(emission);
    }

    return std::make_unique<GLMesh>(
           std::move(vertices),
           std::move(indices ),
           std::move(textures));
  }

  std::vector<MeshTexture> Model::loadMaterialTextures(aiMaterial*        material,
                                                       aiTextureType      type,
                                                       const std::string& typeName)
  {
    std::vector<MeshTexture> textures;
    unsigned int count = material->GetTextureCount(type);
    textures.reserve(count);

    for (unsigned int i = 0; i < count; ++i)
    {
      aiString aiPath;
      material->GetTexture(type, i, &aiPath);
      std::string texPath = aiPath.C_Str();

      // Return cached texture if already loaded
      auto it = std::find_if(m_texturesLoaded.begin(), m_texturesLoaded.end(),
                             [&](const MeshTexture& t){ return t.path == texPath; });
      if (it != m_texturesLoaded.end())
      {
        textures.push_back(*it);
        continue;
      }

      MeshTexture tex;
      tex.ID   = TextureFromFile(texPath.c_str(), m_directory);
      tex.type = typeName;
      tex.path = texPath;

      textures.push_back(tex);
      m_texturesLoaded.push_back(tex); // cache it
    }

    return textures;
  }

  void Model::addBoneData(Vertex& vertex, int boneID, float weight)
  {
    for (int i = 0; i < MAX_BONE_INFLUENCE; ++i)
    {
      if (vertex.boneIDs[i] == -1)
      {
        vertex.boneIDs    [i] = boneID;
        vertex.boneWeights[i] = weight;
        return;
      }
    }
    // All slots full — replace smallest weight if this one is larger
    int   minIdx    = 0;
    float minWeight = vertex.boneWeights[0];
    for (int i = 1; i < MAX_BONE_INFLUENCE; ++i)
    {
      if (vertex.boneWeights[i] < minWeight)
      {
        minWeight = vertex.boneWeights[i];
        minIdx    = i;
      }
    }
    if (weight > minWeight)
    {
      vertex.boneIDs    [minIdx] = boneID;
      vertex.boneWeights[minIdx] = weight;
    }
  }
}