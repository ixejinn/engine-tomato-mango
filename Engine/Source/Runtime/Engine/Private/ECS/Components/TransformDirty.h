#ifndef MANGO_TRANSFORMDIRTY_H
#define MANGO_TRANSFORMDIRTY_H

#include <cstdint>
#include "Utils/BitmaskOperators.h"

namespace tomato
{
    enum class Transform::Dirty : uint8_t
    {
        None        = 0,
        Local       = 1 << 0,
        Hierarchy   = 1 << 1,
        Scale       = 1 << 2
    };

    template<> struct is_bitmask<Transform::Dirty> : std::true_type {};
}

#endif //MANGO_TRANSFORMDIRTY_H