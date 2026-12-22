#include "Engine/RunModeManager.h"
#include "State/State.h"
#include "ECS/SystemFramework/ChangeRunModeEvent.h"
#include "Event/EventDispatcher.h"

namespace tomato
{
    void RunModeManager::SetRunMode(RunMode newMode, State* currState)
    {
        if (runMode_ == newMode)
            return;

        runMode_ = newMode;
        PublishRunMode(currState);
    }

    void RunModeManager::PublishRunMode(State* currState)
    {
        EventDispatcher::Frame().Enqueue(ChangeRunModeEvent{&currState->GetRegistry(), runMode_});
    }
}
