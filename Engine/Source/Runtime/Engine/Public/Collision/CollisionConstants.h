#ifndef MANGO_COLLISIONCONSTANTS_H
#define MANGO_COLLISIONCONSTANTS_H

namespace tomato
{
    inline constexpr float CollisionSkin = 1e-2f;

    inline constexpr float SafetyCoef   = 1.28f;
    inline constexpr float SafetyCoefSq = SafetyCoef * SafetyCoef;
}

#endif //MANGO_COLLISIONCONSTANTS_H