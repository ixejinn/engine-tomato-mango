#ifndef MANGO_COLLISIONCONFIG_H
#define MANGO_COLLISIONCONFIG_H

namespace tomato
{
    inline constexpr float RELATIVE_TOLERANCE    = 1e-3f;
    inline constexpr float RELATIVE_TOLERANCE_SQ = RELATIVE_TOLERANCE * RELATIVE_TOLERANCE;

    inline constexpr float EPSILON    = 1e-4f;
    inline constexpr float EPSILON_SQ = EPSILON * EPSILON;
}

#endif //MANGO_COLLISIONCONFIG_H