#ifndef MANGO_SIMULATIONCONFIG_H
#define MANGO_SIMULATIONCONFIG_H

namespace tomato {
    inline constexpr int FRAME_PER_SECOND{60};
    inline constexpr float FIXED_DELTA_TIME{1.f / FRAME_PER_SECOND};

    inline constexpr int MAX_SIMULATION_NUM_PER_FRAME{3};
}

#endif //MANGO_SIMULATIONCONFIG_H