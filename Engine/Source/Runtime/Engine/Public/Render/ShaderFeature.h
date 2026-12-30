#ifndef MANGO_SHADERFEATURE_H
#define MANGO_SHADERFEATURE_H

#include <cstdint>

namespace tomato
{
    enum class ShaderFeature : uint8_t
    {
        None  = 0,
        Unlit = 1 << 0  // 조명, 그림자 효과 제외
    };

    struct ShaderFeatureMacro
    {
        ShaderFeature feature;
        const char* name;
    };

    inline constexpr ShaderFeatureMacro ShaderFeatureMacros[] =
    {
        {ShaderFeature::Unlit, "UNLIT"}
    };
}

#endif //MANGO_SHADERFEATURE_H