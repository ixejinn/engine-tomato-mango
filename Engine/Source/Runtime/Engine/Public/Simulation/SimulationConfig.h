#ifndef MANGO_SIMULATIONCONFIG_H
#define MANGO_SIMULATIONCONFIG_H

namespace tomato
{
    inline constexpr int FramePerSecond{60};
    inline constexpr float FixedDeltaTime{1.f / FramePerSecond};

    inline constexpr int MaxSimulationsPerFrame{3};
}

#endif //MANGO_SIMULATIONCONFIG_H