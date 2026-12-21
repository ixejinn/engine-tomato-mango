#include "Simulation/Tick/TickClock.h"
#include "Engine/Engine.h"

namespace tomato
{
    int TickClock::GetSimulationCount(TickPolicy policy)
    {
        const std::chrono::steady_clock::time_point cur = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(cur - start_);
        start_ = cur;

        bool discard = (policy == TickPolicy::Discard);
        constexpr std::chrono::milliseconds TickThreshold{250};
        if (discard && elapsed > TickThreshold)
            elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(DT);

        adder_ += elapsed;

        const int pending = static_cast<int>(std::chrono::duration_cast<TickDuration>(adder_).count());
        const int simulationCount = std::min(pending, MaxSimulationsPerFrame);

        adder_ -= std::chrono::duration_cast<std::chrono::nanoseconds>(TickDuration{simulationCount});

        if (discard && pending > MaxSimulationsPerFrame)
            adder_ = std::chrono::nanoseconds::zero();

        return simulationCount;
    }

    void TickClock::ResetTick(PassKey<Engine>)
    {
        tick_ = TickDuration::zero();
        start_ = std::chrono::steady_clock::now();
        adder_ = std::chrono::nanoseconds::zero();
    }
}