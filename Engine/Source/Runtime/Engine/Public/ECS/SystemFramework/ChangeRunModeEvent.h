#ifndef MANGO_CHANGERUNMODEEVENT_H
#define MANGO_CHANGERUNMODEEVENT_H

#include <entt/fwd.hpp>
#include "ECS/SystemFramework/SystemConstants.h"

namespace tomato
{
    struct ChangeRunModeEvent
    {
        entt::registry* registry;
        RunMode newMode;
    };
}

#endif //MANGO_CHANGERUNMODEEVENT_H
