#ifndef MANGO_UNIFORMBLOCKS_H
#define MANGO_UNIFORMBLOCKS_H

#include <glm/glm.hpp>
#include <glad/glad.h>

namespace tomato
{
    /// 셰이더의 layout(binding = N)과 반드시 일치할 것
    namespace UniformBindingPoint
    {
        inline constexpr GLuint View = 0;
    }

    /**
     * GLSL 선언:
     * @code
     * layout(std140, binding = 0) uniform View
     * {
     *      mat4 uViewProj;
     *      mat4 uView;
     *      mat4 uProjection;
     *      vec4 uLightPos;
     * };
     * @endcode
     *
     * @remark OpenGL의 유니폼 블록 오프셋에 맞추기 위해 std140 + 16 바이트 단위의 vec4, mat4만 사용
     */
    struct ViewUniforms
    {
        glm::mat4 viewProj;
        glm::mat4 view;
        glm::mat4 projection;   // for skybox

//        glm::vec4 cameraPos;  // 추후 스페큘러 조명 등에 필요
        glm::vec4 lightPos;     // w 미사용
    };
    static_assert(sizeof(ViewUniforms) == 64 * 3 + 16 * 1, "ViewUniforms must match the std140 layout");
}

#endif //MANGO_UNIFORMBLOCKS_H
