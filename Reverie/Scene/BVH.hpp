#pragma once

#include "Scene/Scene.hpp"
#include <vector>

namespace Reverie
{
  class BVHBuilder
  {
  public:
  
    // -----------------------------------------------------------------------
    // Public entry point.
    //
    // Sorts 'tris' in-place (by SAH bin) and builds a BVH over them.
    // outNodes is cleared and rebuilt from scratch each call.
    //
    // Call this ONCE after all models have been loaded so the BVH covers
    // the entire scene in a single pass.
    // -----------------------------------------------------------------------
    static void BuildInPlace(std::vector<Triangle>& tris,
                             std::vector<BVHNode>&  outNodes);
      
  private:
    // Centroid of a triangle (used for SAH bin assignment)
    static Math::vec3<float> TriCentroid(const Triangle& t);
      
    // Compute tight AABB over tris[start .. start+count-1]
    static void ComputeAABB(const std::vector<Triangle>& tris,
                               int start, int count,
                               Math::vec3<float>& outMin,
                               Math::vec3<float>& outMax);
      
    // Binned SAH split — partitions tris[start..start+count-1] in-place
    // and returns the number of triangles in the left partition.
    static int SAHSplit(std::vector<Triangle>& tris,
                          int start, int count,
                          const Math::vec3<float>& bmin,
                          const Math::vec3<float>& bmax);
      
    // Recursive BVH construction.
    // 'depth' is used to cap recursion and prevent stack overflow on
    // degenerate geometry. Returns the index of the root node created.
    static int BuildRecursive(std::vector<Triangle>& tris,
                               std::vector<BVHNode>& nodes,
                               int start, int count, int depth);
  };

}