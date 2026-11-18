#include "Scene.hpp"
#include "BVH.hpp"
#include "Math/Math.hpp"
#include <float.h>

namespace Reverie
{

  static Math::vec3<float> TransformPoint(const Math::mat4& m, const Math::vec3<float>& p)
  {
    float x = m(0,0) * p.x + m(0,1) * p.y + m(0,2) * p.z + m(0,3);
    float y = m(1,0) * p.x + m(1,1) * p.y + m(1,2) * p.z + m(1,3);
    float z = m(2,0) * p.x + m(2,1) * p.y + m(2,2) * p.z + m(2,3);
    return {x, y, z};
  }

  static Math::vec3<float> TransformNormal(const Math::mat4& normalMat, const Math::vec3<float>& n)
  {
    float x = normalMat(0,0) * n.x + normalMat(0,1) * n.y + normalMat(0,2) * n.z;
    float y = normalMat(1,0) * n.x + normalMat(1,1) * n.y + normalMat(1,2) * n.z;
    float z = normalMat(2,0) * n.x + normalMat(2,1) * n.y + normalMat(2,2) * n.z;
    return Math::Normalize(Math::vec3<float>{x, y, z});
  }

  static Math::vec4<float> TransformPoint(const Math::mat4& m, const Math::vec4<float>& p, float index)
  {
    float x = m(0,0) * p.x + m(0,1) * p.y + m(0,2) * p.z + m(0,3);
    float y = m(1,0) * p.x + m(1,1) * p.y + m(1,2) * p.z + m(1,3);
    float z = m(2,0) * p.x + m(2,1) * p.y + m(2,2) * p.z + m(2,3);
    return {x, y, z, index};
  }

  static Math::vec4<float> TransformNormal(const Math::mat4& normalMat, const Math::vec4<float>& n)
  {
    float x = normalMat(0,0) * n.x + normalMat(0,1) * n.y + normalMat(0,2) * n.z;
    float y = normalMat(1,0) * n.x + normalMat(1,1) * n.y + normalMat(1,2) * n.z;
    float z = normalMat(2,0) * n.x + normalMat(2,1) * n.y + normalMat(2,2) * n.z;
    return Math::Normalize(Math::vec4<float>{x, y, z, 0});
  }

  void Scene::RebuildTriangles()
  {
    triangles.clear();

    for (auto& e : entities)
    {
      e.triangleOffset = triangles.size();

      Math::mat4 normalMat = Math::mat4(e.transform);

      for (Triangle tri : e.localTriangles)
      {
        float matAsFloat;
        std::memcpy(&matAsFloat, &e.materialIndex, sizeof(float));

        tri.v0 = TransformPoint(e.transform, tri.v0, matAsFloat);
        tri.v1 = TransformPoint(e.transform, tri.v1, 0.0f);
        tri.v2 = TransformPoint(e.transform, tri.v2, 0.0f);

        tri.n0 = Normalize(normalMat * tri.n0);
        tri.n1 = Normalize(normalMat * tri.n1);
        tri.n2 = Normalize(normalMat * tri.n2);

        triangles.push_back(tri);
      }
      e.triangleCount = e.localTriangles.size();
    }

    BVHBuilder::BuildInPlace(triangles, bvhNodes);
  }
}