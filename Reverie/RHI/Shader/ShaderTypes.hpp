#pragma once

#include <string>

namespace  Reverie
{
  enum SHADER_TYPE
  {
    SHADER_TYPE_INT,
    SHADER_TYPE_BOOL,
    SHADER_TYPE_FLOAT,
    SHADER_TYPE_VEC2,
    SHADER_TYPE_VEC3,
    SHADER_TYPE_VEC4,
    SHADER_TYPE_MAT2,
    SHADER_TYPE_MAT3,
    SHADER_TYPE_MAT4,
    SHADER_TYPE_SAMPLER1D,
    SHADER_TYPE_SAMPLER2D,
    SHADER_TYPE_SAMPLER3D,
    SHADER_TYPE_SAMPLERCUBE
  };

  struct Uniform
  {
    SHADER_TYPE  type;
    std::string  name;
    int          size;
    unsigned int location;
  };
}
