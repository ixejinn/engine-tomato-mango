#ifndef MANGO_RUNMODEMANAGER_H
#define MANGO_RUNMODEMANAGER_H

#include "ECS/SystemFramework/SystemConstants.h"
#include "State/StateFwd.h"

namespace tomato
{
    class RunModeManager
    {
    public:
        void SetRunMode(RunMode newMode, State* currState);
        RunMode GetRunMode() const { return runMode_; }

        void PublishRunMode(State* currState);

    private:
        RunMode runMode_{RunMode::None};
    };
}

#endif //MANGO_RUNMODEMANAGER_H