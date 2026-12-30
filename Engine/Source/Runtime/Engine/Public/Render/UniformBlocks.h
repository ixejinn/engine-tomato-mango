#ifndef MANGO_UNIFORMBLOCKS_H
#define MANGO_UNIFORMBLOCKS_H

#include <glm/glm.hpp>
#include <glad/glad.h>

namespace tomato
{
    /// 셰이더의 layout(binding = N)과 반드시 일치할 것
    namespace UniformBindingPoint
    {
        inline constexpr GLuint View = 0;           // View.glsl
        inline constexpr GLuint BlobShadow = 1;     // BlobShadow.glsl
        inline constexpr GLuint Light = 2;
    }

    // !!!!!!!!!! 아래 구조체들의 변수명 순서를 수정하지 말 것 !!!!!!!!!!
    // std140에서 구조체와 유니폼 블록의 크기는 16의 배수로 맞추어야 한다. (배치가 깨져 읽는 위치가 달라질 수 있음)

    //// View
    struct ViewUniforms
    {
        glm::mat4 viewProj;
        glm::mat4 view;
        glm::mat4 projection;   // for skybox

//        glm::vec4 cameraPos;  // 추후 스페큘러 조명 등에 필요
        glm::vec4 lightDir;     // w 미사용
    };
    static_assert(
        sizeof(ViewUniforms) == 64 * 3 + 16 * 1 &&
        sizeof(ViewUniforms) % 16 == 0,
        "ViewUniforms must match the std140 layout");

    //// BlobShadow
    struct BlobShadowInfo
    {
        glm::vec3 footPos;
        float radius{0};
    };
    static_assert(
        sizeof(BlobShadowInfo) == 12 + 4 &&
        sizeof(BlobShadowInfo) % 16 == 0,
        "BlobShadowInfo must match the std140 layout");

    inline constexpr int MaxShadows{40};    // shader.fs에 #define 되어 있음

    struct BlobShadowUniforms
    {
        BlobShadowInfo shadows[MaxShadows];
        int count{0};

        // 구조체 크기를 16의 배수로 맞추기 위함
        int padding[3]{};
    };
    static_assert(
        sizeof(BlobShadowUniforms) == 16 * MaxShadows + 4 + 12 &&
        sizeof(BlobShadowUniforms) % 16 == 0,
        "BlobShadowUniforms must match the std140 layout");

    //// Light
    inline constexpr int MaxLights{20};

    struct PointLight
    {
        glm::vec3 position;
        float range;
        glm::vec3 color;
        float strength;
    };
    static_assert(
        sizeof(PointLight) == 12 + 4 + 12 + 4 &&
        sizeof(PointLight) % 16 == 0,
        "PointLight must match the std140 layout");

    struct SpotlightLight
    {
        PointLight light;
        glm::vec3 direction;
        float cosConeAngleInner;
        float cosConeAngleOuter;

        int padding[3]{};
    };
    static_assert(
        sizeof(SpotlightLight) == sizeof(PointLight) + 12 + 4 * 2 + 4 * 3 &&
        sizeof(SpotlightLight) % 16 == 0,
        "SpotlightLight must match the std140 layout");

    struct RingLight
    {
        PointLight light;
        float radius;

        int padding[3]{};
    };
    static_assert(
        sizeof(RingLight) == sizeof(PointLight) + 4 + 12 &&
        sizeof(RingLight) % 16 == 0,
        "RingLight must match the std140 layout");

    struct LightUniforms
    {
        PointLight points[MaxLights];
        SpotlightLight spotlights[MaxLights];
        RingLight rings[MaxLights];

        int pointCount{0};
        int spotlightCount{0};
        int ringCount{0};

        int padding;
    };
    static_assert(
        sizeof(LightUniforms) ==
        sizeof(PointLight) * MaxLights +
        sizeof(SpotlightLight) * MaxLights +
        sizeof(RingLight) * MaxLights +
        4 * 3 + 4 &&
        sizeof(LightUniforms) % 16 == 0,
        "LightUniforms must match the std140 layout");
}

#endif //MANGO_UNIFORMBLOCKS_H
