#ifndef MANGO_TICKTIMER_H
#define MANGO_TICKTIMER_H

#include <string>
#include "Simulation/Tick/TickFwd.h"
#include "Clock/TimerState.h"

namespace tomato
{
    class TickTimer
    {
    public:
        TickTimer() = default;
        TickTimer(std::chrono::hours hr, std::chrono::minutes min, std::chrono::seconds sec);

        [[nodiscard]] TimerState GetState() const { return state_; }

        bool IsTimeUp(Tick curTick);
        std::string GetString(Tick curTick, bool padMinutes = false, bool showHours = false);

        void Start(Tick curTick);
        void Pause(Tick curTick);
        void Reset();

        bool SetTimer(std::chrono::hours hr, std::chrono::minutes min, std::chrono::seconds sec);

        template<typename Rep, typename Period>
        void Add(std::chrono::duration<Rep, Period> adder)
        {
            duration_ += std::chrono::duration_cast<TickDuration>(adder).count();
        }

        template<typename Rep, typename Period>
        void Subtract(std::chrono::duration<Rep, Period> adder)
        {
            duration_ -= std::chrono::duration_cast<TickDuration>(adder).count();
        }

    private:
        void Update(Tick curTick);

        Tick goal_{0};

        Tick duration_{0};
        Tick latest_{0};

        TimerState state_{Idle};
    };
}

#endif //MANGO_TICKTIMER_H
