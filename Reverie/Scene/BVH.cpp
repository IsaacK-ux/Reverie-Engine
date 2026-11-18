#include "BVH.hpp"
#include <algorithm>
#include <limits>
#include <cmath>
#include <stack>
#include <iostream>

namespace Reverie
{

// ===========================================================================
//  Geometry helpers
// ===========================================================================
Math::vec3<float> BVHBuilder::TriCentroid(const Triangle& t)
{
    return (Math::vec3<float>(t.v0.x, t.v0.y, t.v0.z) +
            Math::vec3<float>(t.v1.x, t.v1.y, t.v1.z) +
            Math::vec3<float>(t.v2.x, t.v2.y, t.v2.z)) / 3.0f;
}

void BVHBuilder::ComputeAABB(
    const std::vector<Triangle>& tris,
    int start, int count,
    Math::vec3<float>& outMin,
    Math::vec3<float>& outMax)
{
    const float INF = std::numeric_limits<float>::max();
    outMin = { INF,  INF,  INF};
    outMax = {-INF, -INF, -INF};

    for (int i = start; i < start + count; ++i)
    {
        auto expand = [&](const Math::vec4<float>& v)
        {
            outMin.x = std::min(outMin.x, v.x);
            outMin.y = std::min(outMin.y, v.y);
            outMin.z = std::min(outMin.z, v.z);
            outMax.x = std::max(outMax.x, v.x);
            outMax.y = std::max(outMax.y, v.y);
            outMax.z = std::max(outMax.z, v.z);
        };
        expand(tris[i].v0);
        expand(tris[i].v1);
        expand(tris[i].v2);
    }
}

// ===========================================================================
//  SAH binned split
// ===========================================================================

int BVHBuilder::SAHSplit(
    std::vector<Triangle>& tris,
    int start, int count,
    const Math::vec3<float>& bmin,
    const Math::vec3<float>& bmax)
{
    constexpr int   BINS      = 8;
    constexpr float COST_TRAV = 1.0f;
    constexpr float COST_INT  = 1.0f;

    float bestCost  = std::numeric_limits<float>::max();
    int   bestAxis  = 0;
    int   bestSplit = count / 2; // fallback

    Math::vec3<float> extent = {
        bmax.x - bmin.x,
        bmax.y - bmin.y,
        bmax.z - bmin.z
    };

    auto surfaceArea = [](Math::vec3<float> mn, Math::vec3<float> mx) -> float
    {
        Math::vec3<float> e = {mx.x - mn.x, mx.y - mn.y, mx.z - mn.z};
        return 2.0f * (e.x * e.y + e.y * e.z + e.z * e.x);
    };

    float parentSA = surfaceArea(bmin, bmax);
    if (parentSA < 1e-10f)
        return count / 2;

    for (int axis = 0; axis < 3; ++axis)
    {
        float axisLen = (axis == 0 ? extent.x : axis == 1 ? extent.y : extent.z);
        if (axisLen < 1e-6f) continue;

        struct Bin { Math::vec3<float> mn, mx; int count = 0; };
        Bin bins[BINS];
        for (auto& b : bins) {
            b.mn = { 1e30f,  1e30f,  1e30f};
            b.mx = {-1e30f, -1e30f, -1e30f};
        }

        float axisMin = (axis == 0 ? bmin.x : axis == 1 ? bmin.y : bmin.z);

        for (int i = start; i < start + count; ++i)
        {
            auto  c  = TriCentroid(tris[i]);
            float cv = (axis == 0 ? c.x : axis == 1 ? c.y : c.z);
            int   bi = (int)(BINS * (cv - axisMin) / axisLen);
            bi = std::clamp(bi, 0, BINS - 1);

            bins[bi].count++;
            auto expandBin = [](Bin& b, const Math::vec4<float>& v) {
                b.mn.x = std::min(b.mn.x, v.x); b.mx.x = std::max(b.mx.x, v.x);
                b.mn.y = std::min(b.mn.y, v.y); b.mx.y = std::max(b.mx.y, v.y);
                b.mn.z = std::min(b.mn.z, v.z); b.mx.z = std::max(b.mx.z, v.z);
            };
            expandBin(bins[bi], tris[i].v0);
            expandBin(bins[bi], tris[i].v1);
            expandBin(bins[bi], tris[i].v2);
        }

        // Left prefix sweep
        float leftSA   [BINS] = {};
        int   leftCount[BINS] = {};
        {
            Math::vec3<float> lmn = bins[0].mn, lmx = bins[0].mx;
            int lc = 0;
            for (int b = 0; b < BINS - 1; ++b)
            {
                lc += bins[b].count;
                if (bins[b].count > 0) {
                    lmn.x = std::min(lmn.x, bins[b].mn.x); lmx.x = std::max(lmx.x, bins[b].mx.x);
                    lmn.y = std::min(lmn.y, bins[b].mn.y); lmx.y = std::max(lmx.y, bins[b].mx.y);
                    lmn.z = std::min(lmn.z, bins[b].mn.z); lmx.z = std::max(lmx.z, bins[b].mx.z);
                }
                leftCount[b] = lc;
                leftSA[b]    = surfaceArea(lmn, lmx);
            }
        }

        // Right suffix sweep
        float rightSA   [BINS] = {};
        int   rightCount[BINS] = {};
        {
            Math::vec3<float> rmn = bins[BINS-1].mn, rmx = bins[BINS-1].mx;
            int rc = 0;
            for (int b = BINS - 1; b > 0; --b)
            {
                rc += bins[b].count;
                if (bins[b].count > 0) {
                    rmn.x = std::min(rmn.x, bins[b].mn.x); rmx.x = std::max(rmx.x, bins[b].mx.x);
                    rmn.y = std::min(rmn.y, bins[b].mn.y); rmx.y = std::max(rmx.y, bins[b].mx.y);
                    rmn.z = std::min(rmn.z, bins[b].mn.z); rmx.z = std::max(rmx.z, bins[b].mx.z);
                }
                rightCount[b] = rc;
                rightSA[b]    = surfaceArea(rmn, rmx);
            }
        }

        // Best split plane on this axis
        for (int b = 0; b < BINS - 1; ++b)
        {
            if (leftCount[b] == 0 || rightCount[b+1] == 0) continue;

            float cost = COST_TRAV +
                COST_INT * (leftSA[b]     * leftCount[b] +
                            rightSA[b+1]  * rightCount[b+1]) / parentSA;

            if (cost < bestCost)
            {
                bestCost  = cost;
                bestAxis  = axis;
                bestSplit = b;
            }
        }
    }

    // Partition triangles on the winning axis/bin
    float axisMin = (bestAxis == 0 ? bmin.x : bestAxis == 1 ? bmin.y : bmin.z);
    float axisLen = (bestAxis == 0 ? extent.x : bestAxis == 1 ? extent.y : extent.z);

    auto it = std::partition(
        tris.begin() + start,
        tris.begin() + start + count,
        [&](const Triangle& t)
        {
            auto  c  = TriCentroid(t);
            float cv = (bestAxis == 0 ? c.x : bestAxis == 1 ? c.y : c.z);
            int   bi = (int)(BINS * (cv - axisMin) / axisLen);
            bi = std::clamp(bi, 0, BINS - 1);
            return bi <= bestSplit;
        });

    int left = (int)(it - (tris.begin() + start));

    // Degenerate partition — fall back to midpoint
    if (left == 0 || left == count)
        return count / 2;

    return left;
}

// ===========================================================================
//  Recursive build (internal)
//
//  Depth-limited: beyond MAX_DEPTH we force a leaf regardless of tri count.
//  This prevents stack overflow on degenerate geometry (e.g. many coplanar
//  triangles that SAH can't split cleanly).
// ===========================================================================

static constexpr int MAX_DEPTH      = 64;  // ~2^64 leaves max — plenty
static constexpr int MAX_LEAF_TRIS  = 4;   // triangles per leaf

int BVHBuilder::BuildRecursive(
    std::vector<Triangle>& tris,
    std::vector<BVHNode>&  nodes,
    int start, int count, int depth)
{
    int nodeIdx = (int)nodes.size();
    nodes.push_back({});

    Math::vec3<float> bmin, bmax;
    ComputeAABB(tris, start, count, bmin, bmax);

    nodes[nodeIdx].aabbMin = {bmin.x, bmin.y, bmin.z, 0.0f};
    nodes[nodeIdx].aabbMax = {bmax.x, bmax.y, bmax.z, 0.0f};

    // Force leaf if small enough or depth limit reached
    bool makeLeaf = (count <= MAX_LEAF_TRIS) || (depth >= MAX_DEPTH);

    if (!makeLeaf)
    {
        int leftCount = SAHSplit(tris, start, count, bmin, bmax);

        // SAH returned degenerate split — force leaf
        if (leftCount == 0 || leftCount == count)
            makeLeaf = true;
        else
        {
            nodes[nodeIdx].triStart = -1;
            nodes[nodeIdx].triCount =  0; // internal node

            // IMPORTANT: capture leftCount before recursive calls mutate nodes[]
            int leftChild  = BuildRecursive(tris, nodes, start,             leftCount,         depth + 1);
            int rightChild = BuildRecursive(tris, nodes, start + leftCount, count - leftCount, depth + 1);

            // Re-index after potential reallocation
            nodes[nodeIdx].left  = leftChild;
            nodes[nodeIdx].right = rightChild;

            return nodeIdx;
        }
    }

    // Leaf node
    nodes[nodeIdx].left     = -1;
    nodes[nodeIdx].right    = -1;
    nodes[nodeIdx].triStart = start;
    nodes[nodeIdx].triCount = count;
    return nodeIdx;
}

// ===========================================================================
//  Public entry point
// ===========================================================================

void BVHBuilder::BuildInPlace(
    std::vector<Triangle>& tris,
    std::vector<BVHNode>&  outNodes)
{
    outNodes.clear();

    if (tris.empty())
    {
        std::cerr << "[BVH] BuildInPlace called with empty triangle list.\n";
        return;
    }

    // Upper bound: a full binary tree over N leaves has at most 2N-1 nodes
    outNodes.reserve(tris.size() * 2);

    BuildRecursive(tris, outNodes, 0, (int)tris.size(), 0);

    std::cout << "[BVH] Built " << outNodes.size()
              << " nodes over " << tris.size() << " triangles.\n";
}

}