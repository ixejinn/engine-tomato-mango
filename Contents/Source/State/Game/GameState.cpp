#include "State/Game/GameState.h"
#include <random>

#include "Engine/Engine.h"
#include "ECS/Components/Components.h"
#include "ECS/Entity/Hierarchy.h"
#include "Event/EventDispatcher.h"
#include "Prefab/Prefab.h"
#include "Prefab/UIPrefab.h"
#include "Resource/AssetRegistry.h"
#include "Resource/Render/Mesh.h"
#include "Utils/RegistryEntry.h"
#include "Containers/EntityPool.h"

#include "State/Lobby/LobbyState.h"
#include "Wave/WavePool.h"
#include "Environment/EnvironmentSchedule.h"

REGISTER_STATE(GameState)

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
}

GameState::GameState(Engine& engine) : State(engine) {}
GameState::~GameState() = default;

void GameState::Init()
{
    //// 리소스 등록
    Mesh::Create(Mesh::Primitive::OpenCylinder, 50);

    //// 캐릭터 생성
    std::vector<PlayerId> ids;
    for (const auto& peer : engine_.Network().GetPeers())
        ids.push_back(peer.id);
    std::ranges::sort(ids);

    if (ids.empty())
        ids.push_back(0); // 네트워크 매치가 아니면 로컬 플레이어 캐릭터만 생성

    for (const PlayerId id : ids)
        CreatePlayerCharacter(id);

    //// 파동 풀
    WavePool::EmplaceInContext(registry_);
    engine_.SetRollbackComponent<WavePool>();

    //// 랜딩 이벤트와 파동 생성 연결
    EventDispatcher::Simulation().Connect<LandingEvent, &GameState::OnLandingEvent>(*this);
    //engine_.collisionLayerMtx_.SetCollisionLayer(CollisionLayer::Wave1, CollisionLayer::Wave2, true);

    //engine_.SetLobbyFactory([](Engine& e) { return std::make_unique<LobbyState>(e); });
    //auto btn = UIPrefab::CreateButton(registry_, "Exit", { 80.f, 40.f }, {770.f, 400.f});
    //auto& mouseEvt = registry_.get<MouseEventComponent>(btn);

    //mouseEvt.onClick =
    //    [this](const MouseClickEvent& e)
    //    {
    //        engine_.Network().LeaveMatch();
    //        if(engine_.GetNetMode() == NetMode::NM_Alone)
    //            engine_.SetNextState(std::make_unique<LobbyState>(engine_));
    //    };

    //auto& env = registry_.ctx().emplace<EnvironmentContext>();
    //env.seed = engine_.Network().IsClient()
    //    ? engine_.Network().GetMatchSeed()
    //    : std::random_device{}(); // alone
    //env.allowDebug = true;

}

void GameState::Update() {}

void GameState::Exit()
{
    EventDispatcher::Simulation().Disconnect<LandingEvent, &GameState::OnLandingEvent>(*this);
}

void GameState::CreateDefaultEntities()
{
    //// Ground
    const entt::entity gnd = Prefab::CreateGround(registry_);
    auto& trfGnd = registry_.get<TransformComponent>(gnd);
    trfGnd.SetPosition(0, -3, 0);
    trfGnd.SetScale(20, 0.1, 20);
    registry_.get<RenderComponent>(gnd).color = {0.3f, 0.3f, 0.3f, 1.f};

    auto& stencil = registry_.emplace<StencilComponent>(gnd);
    stencil.func = GL_ALWAYS;
    stencil.writeMask = 1 << 0;
    stencil.ref = 1 << 0;
}

entt::entity GameState::CreatePlayerCharacter(PlayerId id)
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

    EmplaceComponentHierarchy<NoSaveTag>(registry_, player);
    auto& stencil = registry_.emplace<StencilComponent>(player);
    stencil.func = GL_ALWAYS;
    stencil.writeMask = 1 << 0;
    stencil.ref = 1 << 0;

    return player;
}

void GameState::OnLandingEvent(const LandingEvent& event)
{
    if (event.isLandedOnCharacter)
        return;

    if (event.remainingJumpCount == 0)
    {
        auto& playerTrf = registry_.get<TransformComponent>(event.e);
        auto playerFeet = playerTrf.GetWorldPosition();
        playerFeet.y -= playerTrf.GetWorldScale().y * 0.5;
        registry_.ctx().get<WavePool>().Acquire(registry_, event.e, playerFeet);
    }
}
