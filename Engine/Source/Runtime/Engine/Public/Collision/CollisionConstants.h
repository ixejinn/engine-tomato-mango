#ifndef MANGO_COLLISIONCONSTANTS_H
#define MANGO_COLLISIONCONSTANTS_H

namespace tomato
{
    inline constexpr float COLLISION_SKIN = 1e-2f;

    inline constexpr float SAFETY_COEF = 1.28f;
    inline constexpr float SAFETY_COEF_SQ = SAFETY_COEF * SAFETY_COEF;
}

#endif //MANGO_COLLISIONCONSTANTS_H