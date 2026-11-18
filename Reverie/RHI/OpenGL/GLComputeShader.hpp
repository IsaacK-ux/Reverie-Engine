#pragma once

#include "Vender/GL/glew.h"
#include "RHI/ComputeShader.hpp"

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

namespace Reverie
{
  class GLComputeShader : public ComputeShader
  {
  public:
    GLComputeShader(const char* path);
    ~GLComputeShader() override;

    void Bind()   override;
    void Unbind() override;

    void Dispatch(uint32_t x, uint32_t y, uint32_t z) override;
    void MemoryBarrier() override;

    void SetInt    (const char* name, int v)    override;
    void SetFloat  (const char* name, float v)  override;
    void SetFloat3 (const char* name, const Math::vec3<float>& v) override;
    void SetFloat4 (const char* name, const Math::vec4<float>& v) override;
    void SetMat4   (const char* name, const Math::mat4& m) override;

  private:
    GLint Loc(const char* name);
    GLuint m_Program = 0;
  };
}