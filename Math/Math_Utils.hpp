#pragma once

#include "vec2.hpp"
#include "vec3.hpp"
#include "vec4.hpp"

#include <algorithm>
#include <ostream>
#include <istream>

namespace Math
{

  const float PI  = 3.14159265359f;
  const float TAU = 6.28318530717f;

  // vec2
  template<typename T>
  std::ostream& operator<<(std::ostream& os, const vec2<T>& v)
  {
    return os << "(" << v.x << ", " << v.y << ")";
  }

  template<typename T>
  std::istream& operator>>(std::istream& is, vec2<T>& v)
  {
    char c;
    is >> c >> v.x >> c >> v.y >> c;
    return is;
  }

  //vec3
  template<typename T>
  std::ostream& operator<<(std::ostream& os, const vec3<T>& v)
  {
    return os << "(" << v.x << ", " << v.y << ", "  << v.z << ")";
  }

  template<typename T>
  std::istream& operator>>(std::istream& is, vec3<T>& v)
  {
    char c;
    is >> c >> v.x >> c >> v.y >> c >> v.z >> c;
    return is;
  }

  //vec4
  template<typename T>
  std::ostream& operator<<(std::ostream& os, const vec4<T>& v)
  {
    return os << "(" << v.x << ", " << v.y << ", "  << v.z << ", " << v.w << ")";
  }

  template<typename T>
  std::istream& operator>>(std::istream& is, vec4<T>& v)
  {
    char c;
    is >> c >> v.x >> c >> v.y >> c >> v.z >> c >> v.w >> c;
    return is;
  }

  //=========================================================================================
  // Clamp
  //=========================================================================================
  template<typename T>
  inline T clamp(const T& value, const T& min, const T& max)
  {
    if (value < min)
      return min;

    if (value > max)
      return max;

    return value;
  }

  // vec2 Clamp
  template<typename T>
  constexpr vec2<T> Clamp(const vec2<T>& v,
                          const vec2<T>& min,
                          const vec2<T>& max)
  {
    return vec2<T>(
      std::clamp(v.x, min.x, max.x),
      std::clamp(v.y, min.y, max.y)
    );
  }

  // vec3 Clamp
  template<typename T>
  constexpr vec3<T> Clamp(const vec3<T>& v,
                          const vec3<T>& min,
                          const vec3<T>& max)
  {
    return vec3<T>(
      std::clamp(v.x, min.x, max.x),
      std::clamp(v.y, min.y, max.y),
      std::clamp(v.z, min.z, max.z)
    );
  }

  // vec4 Clamp
  template<typename T>
  constexpr vec4<T> Clamp(const vec4<T>& v,
                          const vec4<T>& min,
                          const vec4<T>& max)
  {
    return vec4<T>(
      std::clamp(v.x, min.x, max.x),
      std::clamp(v.y, min.y, max.y),
      std::clamp(v.z, min.z, max.z),
      std::clamp(v.w, min.w, max.w)
    );
  }

  //================================================================================
  // Lerp (generic scalar)
  //================================================================================
  template<typename T>
  constexpr T Lerp(const T& a, const T& b, T t)
  {
    return a + (b - a) * t;
  }

  // vec2 Lerp
  template<typename T>
  constexpr vec2<T> Lerp(const vec2<T>& a,
                         const vec2<T>& b,
                         T t)
  {
    return a + (b - a) * t;
  }

  // vec3 Lerp
  template<typename T>
  constexpr vec3<T> Lerp(const vec3<T>& a,
                         const vec3<T>& b,
                         T t)
  {
    return a + (b - a) * t;
  }

  //==============================================================================
  // Dot
  //==============================================================================

  // vec2 Dot
  template<typename T>
  constexpr T Dot(const vec2<T>& a, const vec2<T>& b)
  {
    return a.x * b.x + a.y * b.y;
  }

  // vec3 Dot
  template<typename T>
  constexpr T Dot(const vec3<T>& a, const vec3<T>& b)
  {
    return a.x * b.x + a.y * b.y + a.z * b.z;
  }

  //==============================================================================
  // Cross
  //==============================================================================

  // vec2 Cross
  template<typename T>
  T Cross(const vec2<T>& a, const vec2<T>& b)
  {
    return a.x * b.y - a.y * b.x;
  }

  // vec3 Cross
  template<typename T>
  vec3<T> Cross(const vec3<T>& a, const vec3<T>& b)
  {
    return  vec3<T>(a.y * b.z - a.z * b.y,
                    a.z * b.x - a.x * b.z,
                    a.x * b.y - a.y * b.x);
  }

  //==============================================================================
  // Normalized
  //==============================================================================

  //vec2 Normalization
  template<typename T>
  inline vec2<T> Normalize(const vec2<T>& v)
  {
    T len = v.length();
    if (len == T{})
      return vec2<T>{};

    return v / len;
  }

  //vec3 Normalization
  template<typename T>
  inline vec3<T> Normalize(const vec3<T>& v)
  {
    T len = v.lenght();
    if (len == T{})
      return vec3<T>{};

    return v / len;
  }

  //vec4 Normalization
  template<typename T>
  inline vec4<T> Normalize(const vec4<T>& v)
  {
    T len = v.lenght();
    if (len == T{})
      return vec4<T>{};

    return v / len;
  }

  //================================================================================
  // Distance
  //================================================================================

  // vec2 
  template<typename T>
  constexpr T DistanceSquared(const vec2<T>& a, const vec2<T>& b)
  {
    T dx = a.x - b.x;
    T dy = a.y - b.y;
    return dx * dx + dy * dy;
  }

  //  vec2 Distance
  template<typename T>
  inline T Distance(const vec2<T>& a, const vec2<T>& b)
  {
    return std::sqrt(DistanceSquared(a, b));
  }

  // vec3
  template<typename T>
  constexpr T DistanceSquared(const vec3<T>& a, const vec3<T>& b)
  {
    T dx = a.x - b.x;
    T dy = a.y - b.y;
    T dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
  }

  //  vec3 Distance 
  template<typename T>
  inline T Distance(const vec3<T>& a, const vec3<T>& b)
  {
    return std::sqrt(DistanceSquared(a, b));
  }

  inline float Deg2Rad(float degrees)
  {
    return degrees / 180.0f * PI;
  }
  inline double Deg2Rad(double degrees)
  {
    return degrees / 180.0 * PI;
  }

  inline float Rad2Deg(float radians)
  {
    return radians / PI * 180.0f;
  }
  inline double Rad2Deg(double radians)
  {
    return radians / PI * 180.0;
  }
}