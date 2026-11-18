#include "Camera.hpp"
#include "GLFW/glfw3.h"

namespace Reverie
{
  // =========================================================================
  // Matrix helpers
  // =========================================================================

  Math::mat4 Camera::GetViewMatrix()
  {
    return Math::mat4::LookAt(Position, Position + Front, Up);
  }

  Math::mat4 Camera::GetOrtho(float left, float right, float bottom,
                               float top, float near, float far)
  {
    return Math::mat4::Ortho(left, right, bottom, top, near, far);
  }

  Math::mat4 Camera::GetProjectionMatrix(float aspectRatio,
                                          float nearPlane,
                                          float farPlane)
  {
    return Math::mat4::Perspective(Math::radians(Zoom),
                                   aspectRatio, nearPlane, farPlane);
  }

  // =========================================================================
  // Keyboard movement
  // =========================================================================
  void Camera::ProcessKeyboard(Camera_Movement direction, float dt)
  {
    float velocity = MovementSpeed * dt;

    if (direction == FORWARD ) Position += Front * velocity;
    if (direction == BACKWARD) Position -= Front * velocity;
    if (direction == LEFT    ) Position -= Right * velocity;
    if (direction == RIGHT   ) Position += Right * velocity;
    if (direction == UP      ) Position += Up    * velocity;
    if (direction == DOWN    ) Position -= Up    * velocity;
  }

  // =========================================================================
  // Mouse look
  // =========================================================================
  bool Camera::ProcessMouseMovement(float xoffset, float yoffset,
                                     bool constrainPitch)
  {
    xoffset *= MouseSensitivity;
    yoffset *= MouseSensitivity;

    Yaw   += xoffset;
    Pitch += yoffset;

    if (constrainPitch)
    {
      if (Pitch >  89.0f) Pitch =  89.0f;
      if (Pitch < -89.0f) Pitch = -89.0f;
    }

    bool moved = false; 

    float newYaw = Yaw;
    float NewPitch = Pitch;

    if (pandingYaw != newYaw || pandingPitch != Pitch)
    {
      pandingYaw = newYaw;
      pandingPitch = NewPitch;
      
      moved = true;
    }

    updateCameraVectors();
    return moved;
  }

  // =========================================================================
  // Scroll zoom
  // =========================================================================
  void Camera::ProcessMouseScroll(float yoffset)
  {
    Zoom -= yoffset;
    if (Zoom <  1.0f) Zoom =  1.0f;
    if (Zoom > 90.0f) Zoom = 90.0f;
  }

  // =========================================================================
  // Process — call once per frame from your update loop
  // Reads the current GLFW window's key state and moves the camera.
  // After moving, resets the ray table so RayTracer sees fresh directions.
  // =========================================================================
  bool Camera::ProcessKeys(float dt)
  {
    GLFWwindow* window = glfwGetCurrentContext();
    if (!window) return false;

    bool moved = false;

    if (glfwGetKey(window, GLFW_KEY_W)            == GLFW_PRESS) { ProcessKeyboard(FORWARD,  dt); moved = true; }
    if (glfwGetKey(window, GLFW_KEY_S)            == GLFW_PRESS) { ProcessKeyboard(BACKWARD, dt); moved = true; }
    if (glfwGetKey(window, GLFW_KEY_A)            == GLFW_PRESS) { ProcessKeyboard(LEFT,     dt); moved = true; }
    if (glfwGetKey(window, GLFW_KEY_D)            == GLFW_PRESS) { ProcessKeyboard(RIGHT,    dt); moved = true; }
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT)   == GLFW_PRESS) { ProcessKeyboard(UP,       dt); moved = true; }
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) { ProcessKeyboard(DOWN,     dt); moved = true; }

    return moved;
  }

  // =========================================================================
  // updateCameraVectors (private)
  // Recomputes Front/Right/Up from Euler angles, then refreshes ray table.
  // =========================================================================
  void Camera::updateCameraVectors()
  {
    Math::vec3<float> front;
    front.x = cos(Math::radians(Yaw))   * cos(Math::radians(Pitch));
    front.y = sin(Math::radians(Pitch));
    front.z = sin(Math::radians(Yaw))   * cos(Math::radians(Pitch));

    Front = Math::Normalize(front);
    Right = Math::Normalize(Math::Cross(Front, WorldUp));
    Up    = Math::Normalize(Math::Cross(Right, Front));
  }
}