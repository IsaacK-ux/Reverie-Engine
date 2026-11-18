#pragma once

#include <cmath>

namespace Math
{
  template<typename T>
  class vec3
  {
  public:
    T x;
    T y;
    T z;

  public:
    vec3() : x(T{}), y(T{}), z(T{}) {}
    vec3(T a) : x(a), y(a), z(a) {}
    vec3(T a, T b, T c) : x(a), y(b), z(c) {}

    bool operator==(const vec3& other) const;
    bool operator!=(const vec3& other) const;

    vec3 operator+() const;
    vec3 operator-() const;

    vec3 operator+(const vec3& other) const;
    vec3 operator-(const vec3& other) const;
    vec3 operator*(const vec3& other) const;
    vec3 operator/(const vec3& other) const;

    vec3& operator+=(const vec3& other);
    vec3& operator-=(const vec3& other);
    vec3& operator*=(const vec3& other);
    vec3& operator/=(const vec3& other);

    vec3 operator*(T scalar) const;
    vec3 operator/(T scalar) const;
    vec3& operator*=(T scalar);
    vec3& operator/=(T scalar);

    T lenghtSquared() const;
    T lenght() const;
  };

  template<typename T>
  inline bool vec3<T>::operator==(const vec3& other) const
  {
    return x == other.x && y == other.y && z == other.z;
  }

  template<typename T>
  inline bool vec3<T>::operator!=(const vec3& other) const
  {
    return !(*this == other);
  }

  template<typename T>
  inline vec3<T> vec3<T>::operator+() const { return *this; }

  template<typename T>
  inline vec3<T> vec3<T>::operator-() const { return vec3<T>(-x, -y, -z); }

  template<typename T>
  inline vec3<T> vec3<T>::operator+(const vec3& other) const
  {
    return vec3<T>(x + other.x, y + other.y, z + other.z);
  }

  template<typename T>
  inline vec3<T> vec3<T>::operator-(const vec3& other) const
  {
    return vec3<T>(x - other.x, y - other.y, z - other.z);
  }

  template<typename T>
  inline vec3<T> vec3<T>::operator*(const vec3& other) const
  {
    return vec3<T>(x * other.x, y * other.y, z * other.z);
  }

  template<typename T>
  inline vec3<T> vec3<T>::operator/(const vec3& other) const
  {
    return vec3<T>(x / other.x, y / other.y, z / other.z);
  }

  template<typename T>
  inline vec3<T>& vec3<T>::operator+=(const vec3& other)
  {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
  }

  template<typename T>
  inline vec3<T>& vec3<T>::operator-=(const vec3& other)
  {
    x -= other.x;
    y -= other.y;
    z -= other.z;
    return *this;
  }

  template<typename T>
  inline vec3<T>& vec3<T>::operator*=(const vec3& other)
  {
    x *= other.x;
    y *= other.y;
    z *= other.z;
    return *this;
  }

  template<typename T>
  inline vec3<T>& vec3<T>::operator/=(const vec3& other)
  {
    x /= other.x;
    y /= other.y;
    z /= other.z;
    return *this;
  }

   template<typename T>
  vec3<T> vec3<T>::operator*(T scalar) const
  {
    return vec3<T>(x * scalar, y * scalar, z * scalar);
  }
  
  template<typename T>
  vec3<T> vec3<T>::operator/(T scalar) const
  {
    if (scalar == T{}) return vec3<T>{};
    return vec3<T>(x / scalar, y / scalar, z / scalar);
  }
  
  template<typename T>
  vec3<T>& vec3<T>::operator*=(T scalar)
  {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    return *this;
  }
  
  template<typename T>
  vec3<T>& vec3<T>::operator/=(T scalar)
  {
    if (scalar == T{}) return *this;

    x /= scalar;
    y /= scalar;
    z /= scalar;
    return *this;
  }

  template<typename T>
  T vec3<T>::lenghtSquared() const
  {
    return x * x + y * y + z * z;
  }

  template<typename T>
  T vec3<T>::lenght() const
  {
    return static_cast<T>(std::sqrt(lenghtSquared()));
  }
}