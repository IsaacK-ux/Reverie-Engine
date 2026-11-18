#pragma once

#include "vec3.hpp"
#include "vec4.hpp"
#include "Math_Utils.hpp"

//needs more work

namespace Math {

  class mat4 
  {
  public:
    float data[16];

    mat4() 
    {
      for (size_t i = 0; i < 16; i++) data[i] = 0.0f;
      data[0] = data[5] = data[10] = data[15] = 1.0f;
    }

    // Access (column-major)
    float& operator()(size_t row, size_t col) 
    {
      return data[col * 4 + row];
    }

    const float& operator()(size_t row, size_t col) const {
      return data[col * 4 + row];
    }

    // Matrix multiplication (column-major correct)
    mat4 operator*(const mat4& rhs) const {
      mat4 result;

      for (size_t col = 0; col < 4; col++) {
        for (size_t row = 0; row < 4; row++) {
          result(row, col) = 0.0f;
          for (size_t k = 0; k < 4; k++) {
            result(row, col) += (*this)(row, k) * rhs(k, col);
          }
        }
      }

      return result;
    }

    static mat4 LookAt(const vec3<float>& eye, const vec3<float>& center, const vec3<float>& up) 
    {
      vec3<float> f = Normalize(center-eye);
      vec3<float> r = Normalize(Cross(f, up));
      vec3<float> u = Cross(r,f);
    
      mat4 result;
      result.data[0]=r.x; result.data[4]=r.y; result.data[8]=r.z; result.data[12]=-Dot(r,eye);
      result.data[1]=u.x; result.data[5]=u.y; result.data[9]=u.z; result.data[13]=-Dot(u,eye);
      result.data[2]=-f.x; result.data[6]=-f.y; result.data[10]=-f.z; result.data[14]=Dot(f,eye);
      result.data[3]=0.0f; result.data[7]=0.0f; result.data[11]=0.0f; result.data[15]=1.0f;
      return result;
    }

    static mat4 Ortho(float left, float right, float bottom, float top, float near, float far) 
    {
      mat4 result;
      result.data[0] = 2.0f / (right-left);
      result.data[5] = 2.0f / (top-bottom);
      result.data[10] = -2.0f / (far-near);
      result.data[12] = -(right+left)/(right-left);
      result.data[13] = -(top+bottom)/(top-bottom);
      result.data[14] = -(far+near)/(far-near);
      result.data[15] = 1.0f;
      return result;
    }

    static mat4 Perspective(float fovRadians, float aspect, float near, float far) 
    {
      mat4 result;
      float tanHalfFov = tan(fovRadians/2.0f);
      result.data[0] = 1.0f / (aspect * tanHalfFov);
      result.data[5] = 1.0f / tanHalfFov;
      result.data[10] = -(far+near)/(far-near);
      result.data[11] = -1.0f;
      result.data[14] = -(2.0f*far*near)/(far-near);
      result.data[15] = 0.0f;
      return result;
    }

    // Vector multiply (column-major)
    vec4<float> operator*(const vec4<float>& v) const 
    {
      vec4<float> r;
      r.x = data[0]*v.x + data[4]*v.y + data[8]*v.z + data[12]*v.w;
      r.y = data[1]*v.x + data[5]*v.y + data[9]*v.z + data[13]*v.w;
      r.z = data[2]*v.x + data[6]*v.y + data[10]*v.z + data[14]*v.w;
      r.w = data[3]*v.x + data[7]*v.y + data[11]*v.z + data[15]*v.w;
      return r;
    }

    // --- Transforms ---
    static mat4 Translate(float x, float y, float z) 
    {
      mat4 r;
      r(0,3) = x;
      r(1,3) = y;
      r(2,3) = z;
      return r;
    }

    static mat4 Scale(float x, float y, float z) 
    {
      mat4 r;
      r(0,0) = x;
      r(1,1) = y;
      r(2,2) = z;
      return r;
    }

    static mat4 Rotate(float angle, const vec3<float>& axis) 
    {
      mat4 r;

      float c = cos(angle);
      float s = sin(angle);
      vec3<float> a = Normalize(axis);

      float x=a.x, y=a.y, z=a.z;

      r(0,0)=c+(1-c)*x*x;
      r(0,1)=(1-c)*x*y+s*z;
      r(0,2)=(1-c)*x*z-s*y;

      r(1,0)=(1-c)*y*x-s*z;
      r(1,1)=c+(1-c)*y*y;
      r(1,2)=(1-c)*y*z+s*x;

      r(2,0)=(1-c)*z*x+s*y;
      r(2,1)=(1-c)*z*y-s*x;
      r(2,2)=c+(1-c)*z*z;

      return r;
    }

    mat4 inverse() const 
    {
      return mat4();
    }

    mat4 transpose() const 
    {
      mat4 result;
      for(size_t row=0;row<4;++row)
        for(size_t col=0;col<4;++col)
          result.data[col+row*4] = data[row+col*4];
      return result;
    }

    static mat4 FromQuaternion(float x, float y, float z, float w)
    {
      mat4 result;
    
      float xx = x * x;
      float yy = y * y;
      float zz = z * z;
    
      float xy = x * y;
      float xz = x * z;
      float yz = y * z;
    
      float wx = w * x;
      float wy = w * y;
      float wz = w * z;
    
      result(0,0) = 1 - 2 * (yy + zz);
      result(0,1) = 2 * (xy - wz);
      result(0,2) = 2 * (xz + wy);
      result(0,3) = 0;
    
      result(1,0) = 2 * (xy + wz);
      result(1,1) = 1 - 2 * (xx + zz);
      result(1,2) = 2 * (yz - wx);
      result(1,3) = 0;
    
      result(2,0) = 2 * (xz - wy);
      result(2,1) = 2 * (yz + wx);
      result(2,2) = 1 - 2 * (xx + yy);
      result(2,3) = 0;
    
      result(3,0) = 0;
      result(3,1) = 0;
      result(3,2) = 0;
      result(3,3) = 1;
    
      return result;
    }

    float& operator[](size_t index) { return data[index]; }
    const float& operator[](size_t index) const { return data[index]; }
  };

  inline float radians(float d) {
    return d * 3.14159265358979323846f / 180.0f;
  }
}