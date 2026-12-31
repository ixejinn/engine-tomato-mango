#include <iostream>
#include "EnvironmentVisualSystem.h"

#include "ECS/Components/Components.h"
#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "Input/KeyStateMap.h"
#include "Utils/RegistryEntry.h"
REGISTER_SYSTEM(tomato::FramePhase::PreRender, tomato::RunMode::Game, EnvironmentVisualSystem)

namespace
{
    constexpr const char* Names[]{ "Normal", "IceAge", "LowGravity", "Typhoon", "Blackout", "Lightning", "Rainbow" };

    /// 1~7: 날씨 강제, 0: 스케줄로 복귀. 새로 눌린 순간에만 적용
    void HandleDebugKeys(EnvironmentContext& envCtx, int& heldKey)
    {
        using tomato::Key;
        constexpr Key Keys[]{ Key::K_0, Key::K_1, Key::K_2, Key::K_3, Key::K_4, Key::K_5, Key::K_6, Key::K_7 };

        int down = -1;
        for (int i = 0; i < 8; ++i)
            if (tomato::KeyStateMap::GetInstance().IsKeyDown(Keys[i]))
                down = i;

        if (down >= 0 && down != heldKey)
            envCtx.forcedType = down - 1;
        heldKey = down;
    }
}

void EnvironmentVisualSystem::Update(tomato::SimContext& simCtx)
{
    auto& reg = simCtx.state->GetRegistry();
    auto* environment = reg.ctx().find<EnvironmentContext>();
    auto* ui = reg.ctx().find<EnvironmentUIContext>();
    if (!environment || !ui || !reg.valid(ui->currentText))
    {
        lastType_ = lastPhase_ = -1;
        return;
    }

    const EnvironmentState& state = environment->current;
    const int type = static_cast<int>(state.type);

    if (environment->allowDebug)
        HandleDebugKeys(*environment, heldKey_);

    auto& text = reg.get<tomato::TextComponent>(ui->currentText);
    std::string name = ToString(state.type);
    if (text.text != name)
    {
        text.text = name;
        text.dirty = true;
    }

    if (reg.valid(ui->warningText))
    {
        auto& warning = reg.get<tomato::TextComponent>(ui->warningText);

        const bool visible = state.warning && (state.localTick / 20) % 2 == 0;
        warning.color.a = visible ? 1.f : 0.f;

        if (state.warning)
        {
            const std::string message = std::string("NEXT: ") + ToString(state.nextType);
            if (warning.text != message)
            {
                warning.text = message;
                warning.dirty = true;
            }
        }
    }

    if (type != lastType_ || state.phase != lastPhase_)
    {
        std::cout << "[Environment] phase " << state.phase << ": " << Names[type] << '\n';
        lastType_ = type;
        lastPhase_ = state.phase;
        warned_ = false;
    }

    if (state.warning && !warned_)
    {
        std::cout << "[Environment] next: " << Names[static_cast<int>(state.nextType)] << '\n';
        warned_ = true;
    }
}

std::string EnvironmentVisualSystem::ToString(EnvironmentType type)
{
    switch (type)
    {
    case EnvironmentType::Normal:
        return "Normal";
        
    case EnvironmentType::IceAge:
        return "IceAge";
        
    case EnvironmentType::Lightning:
        return "Lightning";
        
    case EnvironmentType::Blackout:
        return "Blackout";
        
    case EnvironmentType::LowGravity:
        return "LowGravity";
        
    case EnvironmentType::Rainbow:
        return "Rainbow";
       
    case EnvironmentType::Typhoon:
        return "Typhoon";
    }

    return "None";
}
