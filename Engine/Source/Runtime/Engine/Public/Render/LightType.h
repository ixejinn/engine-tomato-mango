#ifndef MANGO_LIGHTTYPE_H
#define MANGO_LIGHTTYPE_H

#include <cstdint>
#include "Serialization/Json.h"

namespace tomato
{
#define TMT_LIGHT_TYPE_LIST(X)  \
    X(Point, "Point")           \
    X(Spotlight, "Spotlight")   \
    X(Ring, "Ring")

    enum class LightType : uint8_t
    {
#define X(Enum, Display) Enum,
        TMT_LIGHT_TYPE_LIST(X)
#undef X
    };

    struct LightTypeMeta
    {
        LightType type;
        const char* name;
    };

    inline constexpr LightTypeMeta LightTypeMetas[]
    {
#define X(Enum, Display) {LightType::Enum, Display},
        TMT_LIGHT_TYPE_LIST(X)
#undef X
    };

#undef TMT_LIGHT_TYPE_LIST

    NLOHMANN_JSON_SERIALIZE_ENUM(
        LightType,
        {
            {LightType::Point, "Point"},
            {LightType::Spotlight, "Spotlight"},
            {LightType::Ring, "Ring"},
        }
    )
}

#endif //MANGO_LIGHTTYPE_H