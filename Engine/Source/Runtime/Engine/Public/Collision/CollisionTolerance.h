#ifndef MANGO_COLLISIONCONFIG_H
#define MANGO_COLLISIONCONFIG_H

namespace tomato
{
    inline constexpr float RelativeTolerance   = 1e-3f;
    inline constexpr float RelativeToleranceSq = RelativeTolerance * RelativeTolerance;

    inline constexpr float Epsilon   = 1e-4f;
    inline constexpr float EpsilonSq = Epsilon * Epsilon;
}

#endif //MANGO_COLLISIONCONFIG_H