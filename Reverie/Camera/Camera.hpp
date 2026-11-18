#pragma once

#include "Math/Math.hpp"
#include "Core/Time/Timestep.hpp"

#include <vector>

namespace Reverie
{
  enum Camera_Movement
  {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN
  };

  class Camera
  {
  public:
    Math::vec3<float> Position;
    Math::vec3<float> Front;
    Math::vec3<float> Up;
    Math::vec3<float> Right;
    Math::vec3<float> WorldUp;
    
    Math::mat4 inverseView;
    Math::mat4 InverseProjection;

    // -----------------------------------------------------------------------
    // Camera parameters
    // -----------------------------------------------------------------------
    float    Zoom;
    float    Yaw;
    float    Pitch;
    float    MovementSpeed;
    float    MouseSensitivity;
    uint32_t Width;
    uint32_t Height;

    float pandingYaw;
    float pandingPitch;

    // -----------------------------------------------------------------------
    // Constructor
    // -----------------------------------------------------------------------
    Camera(Math::vec3<float> position = Math::vec3(0.0f, 0.0f,  0.0f),
           Math::vec3<float> up       = Math::vec3(0.0f, 1.0f,  0.0f),
           float      yaw      = -90.0f,
           float      pitch    =   0.0f)
      : Position(position)
      , Front(Math::vec3(0.0f, 0.0f, -1.0f))
      , WorldUp(up)
      , Zoom(45.0f)
      , Yaw(yaw)
      , Pitch(pitch)
      , MovementSpeed(10.0f)
      , MouseSensitivity(1.0f)
    {
      updateCameraVectors();
    }

    // -----------------------------------------------------------------------
    // Matrix helpers
    // -----------------------------------------------------------------------
    Math::mat4 GetViewMatrix();
    Math::mat4 GetOrtho(float left, float right, float bottom, float top,
                        float near, float far);
    Math::mat4 GetProjectionMatrix(float aspectRatio,
                                   float nearPlane,
                                   float farPlane);

    // -----------------------------------------------------------------------
    // Camera control
    // -----------------------------------------------------------------------

    bool ProcessKeys(float dt);
    bool ProcessMouseMovement(float xoffset, float yoffset,
                              bool constrainPitch = true);

    void ProcessKeyboard(Camera_Movement direction, float dt);
    void ProcessMouseScroll(float yoffset);

  private:
    void updateCameraVectors();
  };

}