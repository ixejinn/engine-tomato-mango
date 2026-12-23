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
        inline constexpr GLuint BlobShadow = 1;
    }

    // !!!!!!!!!! 아래 구조체들의 변수명 순서를 수정하지 말 것 !!!!!!!!!!

    /**
     * GLSL:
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

    /**
     * GLSL:
     * @code
     * struct BlobShadowInfo
     * {
     *     vec3 footPos;
     *     float radius;
     * };
     * @endcode
     */
    struct BlobShadowInfo
    {
        glm::vec3 footPos;
        float radius{0};
    };
    static_assert(sizeof(BlobShadowInfo) == 12 + 4, "BlobShadowInfo must match the std140 layout");

    inline constexpr int MaxShadows{40};    // shader.fs에 #define 되어 있음

    /**
     * GLSL:
     * @code
     * layout(std140, binding = 1) uniforms BlobShadow
     * {
     *     BlobShadowInfo shadows[MAX_SHADOWS];
     *     int count;
     * };
     * @endcode
     */
    struct BlobShadowUniforms
    {
        BlobShadowInfo shadows[MaxShadows];
        int count{0};
    };
    static_assert(sizeof(BlobShadowUniforms) == 16 * MaxShadows + 4, "BlobShadowUniforms must match the std140 layout");
}

#endif //MANGO_UNIFORMBLOCKS_H
