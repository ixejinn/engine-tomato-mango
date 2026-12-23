#ifndef MANGO_WAVETESTSTATE_H
#define MANGO_WAVETESTSTATE_H

#include "State/State.h"
#include "Network/NetTypes.h"
#include "Collision/CollisionEventFwd.h"

class WaveTestState : public tomato::State
{
public:
    explicit WaveTestState(tomato::Engine& engine);
    ~WaveTestState() override;

    void Init() override;
    void Update() override;
    void Exit() override;

    void CreateDefaultEntities() override;

private:
    entt::entity CreatePlayerCharacter(tomato::PlayerId id);
};

#endif //MANGO_WAVETESTSTATE_H
