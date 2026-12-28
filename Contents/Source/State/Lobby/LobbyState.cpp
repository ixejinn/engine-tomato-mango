#include "State/Lobby/LobbyState.h"
#include "Engine/Engine.h"

#include "ECS/Components/Components.h"
#include "ECS/Entity/Hierarchy.h"

#include "Resource/AssetRegistry.h"
#include "Resource/Audio/Audio.h"
#include "Resource/Render/Mesh.h"
#include "Resource/Render/Shader.h"
#include "Resource/Render/Texture.h"
#include "Resource/Render/ParticleEffect.h"
#include "Resource/PathManager.h"

#include "Input/PlayerInput.h"
#include "Input/InputAction.h"
#include "Input/KeyConstants.h"

#include "Utils/Logger.h"
#include "Utils/RegistryEntry.h"

#include "Event/EventDispatcher.h"

#include "Prefab/Prefab.h"
#include "Prefab/UIPrefab.h"

#include "State/Game/GameState.h"
#include "State/NetTest/NetTestState.h"

REGISTER_STATE(LobbyState)

using namespace tomato;

LobbyState::LobbyState(Engine& engine) : State(engine) {}

LobbyState::~LobbyState() = default;

void LobbyState::Init()
{
    //Prefab::CreateCamera(registry_, true, true, "Camera");

    auto btn = UIPrefab::CreateButton(registry_, "Match Start", {150.f, 80.f});
    auto& mouseEvt = registry_.get<MouseEventComponent>(btn);

	mouseEvt.onClick =
		[this](const MouseClickEvent& e)
		{
			uiController_.onMatchRequest(e);
			engine_.Network().RequestMatch();
		};

	auto cancelBtn = UIPrefab::CreateButton(registry_, "Match Cancel", { 150.f, 80.f }, {0.f, 100.f});
	auto& mouseCancelEvt = registry_.get<MouseEventComponent>(cancelBtn);
	mouseCancelEvt.onClick =
		[this](const MouseClickEvent& e)
		{
			engine_.Network().CancelMatch();
		};

	auto inputText = UIPrefab::CreateTextInputField(registry_, { 100.f, 50.f }, { 0.f, 200.f }, UIPrefab::GetCanvas(registry_));
	auto okBtn = UIPrefab::CreateButton(registry_, "OK", { 50.f, 50.f }, { 120.f, 200.f });
	auto& okBtnEvt = registry_.get<MouseEventComponent>(okBtn);
	okBtnEvt.onClick =
		[this, inputText](const MouseClickEvent& e)
		{
			auto& hierarchy = registry_.get<HierarchyComponent>(inputText);
			std::string nickname{ };
			for (auto child : hierarchy.children)
			{
				if (registry_.all_of<TextComponent>(child))
				{
					const auto& text = registry_.get<TextComponent>(child);
					nickname = text.text;
					engine_.Network().SetName(nickname);
					std::cout << nickname << '\n';
					break;
				}
			}
		};
		
}

void LobbyState::Update()
{
	// engine_.TryStartGame(std::make_unique<GameState>(engine_));
	if(engine_.Network().IsGameStartReady())
		engine_.StartGame(std::make_unique<NetTestState>(engine_));
}

void LobbyState::Exit()
{
}
