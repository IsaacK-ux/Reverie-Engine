#pragma once

#include <cmath>

namespace Math
{
  template<typename T>
  class vec2
  {
  public:
    T x;
    T y;

    vec2() : x(T{}), y(T{}) {}
    vec2(T a) : x(a), y(a) {}
    vec2(T a, T b) : x(a), y(b) {}

    bool operator==(const vec2& other) const;
    bool operator!=(const vec2& other) const;

    vec2 operator+() const;
    vec2 operator-() const;

    T& operator[](size_t index) { return index == 0 ? x : y; }
    const T& operator[](size_t index) const { return index == 0 ? x : y; }

    vec2 operator+(const vec2& other) const;
    vec2 operator-(const vec2& other) const;
    vec2 operator*(const vec2& other) const;
    vec2 operator/(const vec2& other) const;

    vec2& operator+=(const vec2& other);
    vec2& operator-=(const vec2& other);
    vec2& operator*=(const vec2& other);
    vec2& operator/=(const vec2& other);

    vec2 operator*(T scalar) const;
    vec2 operator/(T scalar) const;
    vec2& operator*=(T scalar);
    vec2& operator/=(T scalar);

    T lengthSquared() const;
    T length() const;

    static vec2<T> Reverie()  { return {T{} , T{}};  }
    static vec2<T> One()   { return {T{1}, T{1}}; }

    static vec2<T> Up()    { return {T{}, T{1}};  }
    static vec2<T> Down()  { return {T{}, -T{1}}; }

    static vec2<T> Right() { return {T{1} , T{}}; }
    static vec2<T> Left()  { return {-T{1}, T{}}; }

  };

  template<typename T>
  inline bool vec2<T>::operator==(const vec2<T>& other) const
  {    
    return x == other.x && y == other.y;
  }

  template<typename T>
  inline bool vec2<T>::operator!=(const vec2<T>& other) const
  {
    return !(*this == other);
  } 

  template<typename T>
  inline vec2<T> vec2<T>::operator+() const
  {
    return *this;
  }

  template<typename T>
  inline vec2<T> vec2<T>::operator-() const
  {
    return vec2<T>(-x, -y);
  }

  template<typename T>
  inline vec2<T> vec2<T>::operator+(const vec2<T>& other) const
  {
    return vec2<T>(x + other.x, y + other.y);
  }

  template<typename T>
  inline vec2<T> vec2<T>::operator-(const vec2<T>& other) const
  {
    return vec2<T>(x - other.x, y - other.y);
  }

  template<typename T>
  inline vec2<T> vec2<T>::operator*(const vec2<T>& other) const
  {
    return vec2<T>(x * other.x, y * other.y); 
  }

  template<typename T>
  inline vec2<T> vec2<T>::operator/(const vec2<T>& other) const
  {
    return vec2<T>(x / other.x, y / other.y);
  }

  template<typename T>
  inline vec2<T>& vec2<T>::operator+=(const vec2<T>& other)
  {
    x += other.x;
    y += other.y;
    return *this;
  }

  template<typename T>
  inline vec2<T>& vec2<T>::operator-=(const vec2<T>& other)
  {
    x -= other.x;
    y -= other.y;
    return *this;
  }

  template<typename T>
  inline vec2<T>& vec2<T>::operator*=(const vec2<T>& other)
  {
    x *= other.x;
    y *= other.y;
    return *this;
  }

  template<typename T>
  inline vec2<T>& vec2<T>::operator/=(const vec2<T>& other)
  {
    x /= other.x;
    y /= other.y;
    return *this;
  }

  template<typename T>
  inline T vec2<T>::lengthSquared() const
  {
    return x * x + y * y;
  }

  template<typename T>
  inline T vec2<T>::length() const
  {    
    return static_cast<T>(std::sqrt(lengthSquared()));
  }

  template<typename T>
  vec2<T> vec2<T>::operator*(T scalar) const
  {
    return vec2<T>(x * scalar, y * scalar);
  }
  
  template<typename T>
  vec2<T> vec2<T>::operator/(T scalar) const
  {
    if (scalar == T{}) return vec2<T>{};
    return vec2<T>(x / scalar, y / scalar);
  }
  
  template<typename T>
  vec2<T>& vec2<T>::operator*=(T scalar)
  {
    x *= scalar;
    y *= scalar;
    return *this;
  }
  
  template<typename T>
  vec2<T>& vec2<T>::operator/=(T scalar)
  {
    if (scalar == T{}) return *this;

    x /= scalar;
    y /= scalar;
    return *this;
  }
}