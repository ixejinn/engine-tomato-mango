#ifndef MANGO_GAMESTATE_H
#define MANGO_GAMESTATE_H

#include "State/State.h"
#include "Network/NetTypes.h"
#include "GameObject/Character/CharacterFwd.h"

class GameState : public tomato::State
{
public:
    explicit GameState(tomato::Engine& engine);
    ~GameState();

    void Init() override;
    void Update() override;
    void Exit() override;

    void CreateDefaultEntities() override;

private:
    entt::entity CreatePlayerCharacter(tomato::PlayerId id);

    void OnLandingEvent(const tomato::LandingEvent& event);
};

#endif //MANGO_GAMESTATE_H