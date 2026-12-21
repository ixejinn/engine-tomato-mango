#ifndef MANGO_STATEFWD_H
#define MANGO_STATEFWD_H

#include <array>
#include "Containers/Timeline.h"
#include "Input/ActionSnapshot.h"
#include "Engine/GameplayConfig.h"

namespace tomato
{
    class State;

    using PlayerInputTimelines = std::array<Timeline<ActionSnapshot>, MaxMatchPlayers>;

    namespace Event
    {
        struct ChangeStateRequest;
    }
}

#endif //MANGO_STATEFWD_H