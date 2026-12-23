#include "State/WaveTest/WaveTestState.h"
#include "Engine/Engine.h"
#include "ECS/Components/Components.h"
#include "ECS/Entity/Hierarchy.h"
#include "Collision/CollisionEvent.h"
#include "Event/EventDispatcher.h"
#include "Prefab/Prefab.h"
#include "Utils/RegistryEntry.h"

#include "Containers/EntityPool.h"
#include "State/Game/WavePool.h"

REGISTER_STATE(WaveTestState)

using namespace tomato;

namespace
{
    struct PlayerSpawnSetting
    {
        glm::vec3 position;
        glm::vec4 color;
    };

    constexpr PlayerSpawnSetting PLAYER_SPAWN_SETTINGS[] =
    {
        { glm::vec3( 1.5f, -1.f,  1.5f), glm::vec4(0.f,  1.f,  1.f,  1.f) },
        { glm::vec3(-1.5f, -1.f,  1.5f), glm::vec4(0.f,  0.5f, 0.2f, 1.f) },
        { glm::vec3( 1.5f, -1.f, -1.5f), glm::vec4(1.f,  0.6f, 0.f,  1.f) },
        { glm::vec3(-1.5f, -1.f, -1.5f), glm::vec4(0.8f, 0.3f, 0.9f, 1.f) }
    };

    void EmplaceHierarchyNoSaveTag(entt::registry& reg, const entt::entity root)
    {
        reg.emplace_or_replace<NoSaveTag>(root);

        if (const auto* hierarchy = reg.try_get<HierarchyComponent>(root))
        {
            for (const entt::entity child : hierarchy->children)
                EmplaceHierarchyNoSaveTag(reg, child);
        }
    }
}

WaveTestState::WaveTestState(Engine& engine) : State(engine) {}
WaveTestState::~WaveTestState() = default;

void WaveTestState::Init()
{
    //// 캐릭터 생성
    std::vector<PlayerId> ids;
    for (const auto& peer : engine_.Network().GetPeers())
        ids.push_back(peer.id);
    std::ranges::sort(ids);

    if (ids.empty())
        ids.push_back(0); // 네트워크 매치가 아니면 로컬 플레이어 캐릭터만 생성

    for (const PlayerId id : ids)
    {
        const entt::entity character = CreatePlayerCharacter(id);
        EmplaceHierarchyNoSaveTag(registry_, character);
    }
    
}

void WaveTestState::Update() {}

void WaveTestState::Exit()
{
}

void WaveTestState::CreateDefaultEntities()
{
    //// Ground
    const entt::entity gnd = Prefab::CreateGround(registry_);
    auto& trfGnd = registry_.get<TransformComponent>(gnd);
    trfGnd.SetPosition(0, -3, 0);
    trfGnd.SetScale(20, 0.1, 20);
    registry_.get<RenderComponent>(gnd).color = {0.719f, 0.839f, 0.573f, 1.f};
}

entt::entity WaveTestState::CreatePlayerCharacter(const PlayerId id)
{
    if (id >= std::size(PLAYER_SPAWN_SETTINGS))
    {
        TMT_WARN << "No spawn setting for player " << static_cast<int>(id);
        return entt::null;
    }

    const PlayerSpawnSetting& spawnSet = PLAYER_SPAWN_SETTINGS[id];

    const entt::entity player = Prefab::CreateCharacter(registry_, true, "Player " + std::to_string(id));
    registry_.get<TransformComponent>(player).SetPosition(spawnSet.position);
    registry_.get<RenderComponent>(player).color = spawnSet.color;

    registry_.get<PlayerControlledComponent>(player).playerIdx = id;

    EmplaceHierarchyNoSaveTag(registry_, player);

    return player;
}
