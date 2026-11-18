#pragma once

#include <cmath>

namespace Math
{
  template<typename T>
  class vec4
  {
  public:
    T x;
    T y;
    T z;
    T w;

  public:
    vec4() : x(T{}), y(T{}), z(T{}), w(T{}) {}
    vec4(T a) : x(a), y(a), z(a), w(a) {}
    vec4(T a, T b, T c, T d) : x(a), y(b), z(c), w(d) {}

    bool operator==(const vec4& other) const;
    bool operator!=(const vec4& other) const;

    vec4 operator+() const;
    vec4 operator-() const;

    vec4 operator+(const vec4& other) const;
    vec4 operator-(const vec4& other) const;
    vec4 operator*(const vec4& other) const;
    vec4 operator/(const vec4& other) const;

    vec4& operator+=(const vec4& other);
    vec4& operator-=(const vec4& other);
    vec4& operator*=(const vec4& other);
    vec4& operator/=(const vec4& other);

    vec4 operator*(T scalar) const;
    vec4 operator/(T scalar) const;
    vec4& operator*=(T scalar);
    vec4& operator/=(T scalar);

    T lenghtSquared() const;
    T lenght() const;
  };

  template<typename T>
  T vec4<T>::lenght() const
  {
    return static_cast<T>(std::sqrt(lenghtSquared()));
  }

  template<typename T>
  T vec4<T>::lenghtSquared() const
  {
    return x * x + y * y + z * z + w * w;
  }

  template<typename T>
  inline bool vec4<T>::operator==(const vec4& other) const
  {
    return x == other.x && y == other.y && z == other.z && w == other.w;
  }

  template<typename T>
  inline bool vec4<T>::operator!=(const vec4& other) const
  {
    return !(*this == other);
  }

  template<typename T>
  inline vec4<T> vec4<T>::operator+() const { return *this; }

  template<typename T>
  inline vec4<T> vec4<T>::operator-() const { return vec4<T>(-x, -y, -z, -w); }

  template<typename T>
  inline vec4<T> vec4<T>::operator+(const vec4& other) const
  {
    return vec4<T>(x + other.x, y + other.y, z + other.z, w + other.w);
  }

  template<typename T>
  inline vec4<T> vec4<T>::operator-(const vec4& other) const
  {
    return vec4<T>(x - other.x, y - other.y, z - other.z, w - other.w);
  }

  template<typename T>
  inline vec4<T> vec4<T>::operator*(const vec4& other) const
  {
    return vec4<T>(x * other.x, y * other.y, z * other.z, w * other.w);
  }

  template<typename T>
  inline vec4<T> vec4<T>::operator/(const vec4& other) const
  {
    return vec4<T>(x / other.x, y / other.y, z / other.z, w / other.w);
  }

  template<typename T>
  inline vec4<T>& vec4<T>::operator+=(const vec4& other)
  {
    x += other.x;
    y += other.y;
    z += other.z;
    w += other.w;
    return *this;
  }

  template<typename T>
  inline vec4<T>& vec4<T>::operator-=(const vec4& other)
  {
    x -= other.x;
    y -= other.y;
    z -= other.z;
    w -= other.w;
    return *this;
  }

  template<typename T>
  inline vec4<T>& vec4<T>::operator*=(const vec4& other)
  {
    x *= other.x;
    y *= other.y;
    z *= other.z;
    w *= other.w;
    return *this;
  }

  template<typename T>
  inline vec4<T>& vec4<T>::operator/=(const vec4& other)
  {
    x /= other.x;
    y /= other.y;
    z /= other.z;
    w /= other.w;
    return *this;
  }

   template<typename T>
  vec4<T> vec4<T>::operator*(T scalar) const
  {
    return vec4<T>(x * scalar, y * scalar, z * scalar, w * scalar);
  }
  
  template<typename T>
  vec4<T> vec4<T>::operator/(T scalar) const
  {
    if (scalar == T{}) return vec4<T>{};
    return vec4<T>(x / scalar, y / scalar, z / scalar, w / scalar);
  }
  
  template<typename T>
  vec4<T>& vec4<T>::operator*=(T scalar)
  {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    w *= scalar;
    return *this;
  }
  
  template<typename T>
  vec4<T>& vec4<T>::operator/=(T scalar)
  {
    if (scalar == T{}) return *this;

    x /= scalar;
    y /= scalar;
    z /= scalar;
    w /= scalar;
    return *this;
  }
}