#ifndef MANGO_UNIFORMBUFFER_H
#define MANGO_UNIFORMBUFFER_H

#include <type_traits>
#include <glad/glad.h>

namespace tomato
{
    /**
     * @brief UBO(GPU 버퍼) 하나의 수명을 관리하는 RAII 래퍼 클래스
     */
    class UniformBuffer
    {
    public:
        UniformBuffer(GLsizeiptr size, GLuint bindingPoint);
        ~UniformBuffer();

        UniformBuffer(const UniformBuffer&) = delete;
        UniformBuffer& operator=(const UniformBuffer&) = delete;

        void Update(const void* data, GLsizeiptr size, GLintptr offset = 0) const;

        template<typename T>
        void Update(const T& data) const
        {
            static_assert(std::is_trivially_copyable_v<T>, "UBO data must be trivially copyable");
            Update(&data, static_cast<GLsizeiptr>(sizeof(T)));
        }

        void Bind() const;

        GLuint GetHandle() const { return bufferID_; }
        GLuint GetBindingPoint() const { return bindingPoint_; }

    private:
        GLuint bufferID_{0};
        GLsizeiptr size_{0};
        GLuint bindingPoint_{0};
    };
}

#endif //MANGO_UNIFORMBUFFER_H
