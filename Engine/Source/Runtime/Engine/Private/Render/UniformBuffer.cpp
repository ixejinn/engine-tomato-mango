#include "Render/UniformBuffer.h"
#include "Utils/Logger.h"

namespace tomato
{
    UniformBuffer::UniformBuffer(GLsizeiptr size, GLuint bindingPoint)
    : size_(size), bindingPoint_(bindingPoint)
    {
        glCreateBuffers(1, &bufferID_);
        glNamedBufferStorage(bufferID_, size_, nullptr, GL_DYNAMIC_STORAGE_BIT);
        Bind();
    }

    UniformBuffer::~UniformBuffer()
    {
        if (bufferID_)
            glDeleteBuffers(1, &bufferID_);
    }

    void UniformBuffer::Update(const void* data, const GLsizeiptr size, const GLintptr offset) const
    {
        if (offset + size > size_)
        {
            TMT_ERR << "Out of range (offset " << offset << " + size " << size << " > " << size_ << ")";
            return;
        }

        glNamedBufferSubData(bufferID_, offset, size, data);
    }

    void UniformBuffer::Bind() const
    {
        glBindBufferBase(GL_UNIFORM_BUFFER, bindingPoint_, bufferID_);
    }
}