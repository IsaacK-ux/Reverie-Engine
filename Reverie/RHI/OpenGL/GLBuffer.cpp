#include "GLBuffer.hpp"
#include "Vender/GL/glew.h"

namespace Reverie
{
  GLBuffer::GLBuffer(size_t size, BufferUsage usage)
  {
    GLenum gl_usage = (usage == BufferUsage::Static) ? GL_STATIC_DRAW : GL_DYNAMIC_DRAW;
    
    glGenBuffers(1, &m_Handle);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_Handle);
    glBufferData(GL_SHADER_STORAGE_BUFFER, size, nullptr, gl_usage);
  }

  GLBuffer::~GLBuffer() { glDeleteBuffers(1, &m_Handle); }

  void GLBuffer::Upload(const void* data, size_t size)
  {
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_Handle);
    glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, size, data);
  }

  void GLBuffer::Bind(uint32_t slot)
  {
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, slot, m_Handle);
  }

  void GLBuffer::Unbind()
  {
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
  }
}