#ifndef MANGO_BLENDMODE_H
#define MANGO_BLENDMODE_H

#include <cstdint>
#include "Render/GLStateCache.h"
#include "Serialization/Json.h"

namespace tomato
{
#define TMT_BLEND_MODE_LIST(X)    \
    X(Opaque,      "Opaque")      \
    X(Translucent, "Translucent") \
    X(Additive,    "Additive")

    enum class BlendMode : uint8_t
    {
#define X(Enum, Display) Enum,
        TMT_BLEND_MODE_LIST(X)
#undef X
        COUNT
    };

    struct BlendModeMeta
    {
        BlendMode mode;
        const char* name;
    };

    inline constexpr BlendModeMeta BlendModeMetas[]
    {
#define X(Enum, Display) {BlendMode::Enum, Display},
        TMT_BLEND_MODE_LIST(X)
#undef X
    };

#undef TMT_BLEND_MODE_LIST

    NLOHMANN_JSON_SERIALIZE_ENUM(
        BlendMode,
        {
            {BlendMode::Opaque, "Opaque"},
            {BlendMode::Translucent, "Translucent"},
            {BlendMode::Additive, "Additive"},
        }
    )

    constexpr BlendState GetBlendState(const BlendMode mode) noexcept
    {
        switch (mode)
        {
            case BlendMode::Opaque:
            default:
                return BlendState{ .enabled = false };

            case BlendMode::Translucent:
                return BlendState{ .enabled = true };

            case BlendMode::Additive:
                return BlendState
                {
                    .enabled = true,
                    .dstColor = GL_ONE,
                    .srcAlpha = GL_ZERO,
                    .dstAlpha = GL_ONE
                };
        }
    }
}

#endif //MANGO_BLENDMODE_H