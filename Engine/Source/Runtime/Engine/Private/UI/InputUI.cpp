#include "UI/InputUI.h"
#include "Input/InputEvents.h"
#include "Input/KeyStateMap.h"

#include "ECS/SystemFramework/SystemUpdateContexts.h"
#include "ECS/SystemFramework/ChangeRunModeEvent.h"
#include "ECS/Components/Render.h"
#include "ECS/Components/UI.h"
#include "ECS/Components/Text.h"
#include "ECS/Components/InputField.h"
#include "ECS/Components/UIEvents.h"
#include "ECS/Components/Hierarchy.h"
#include "ECS/Components/ActiveTag.h"
#include "Services/Window.h"
#include "Event/EventDispatcher.h"
#include "State/State.h"

namespace tomato
{
    InputUI::InputUI()
    {
        EventDispatcher::Frame().Connect<ChangeRunModeEvent, &InputUI::OnChangeRunMode>(*this);
    }

	bool InputUI::OnKeyEvent(const KeyEvent& keyEvent)
	{
		if (currentStatePtr_ == nullptr)
			return true;

		if (keyEvent.key > Key::RightMouseButton)
		{
			if (focusedInputField_ == entt::null)
				return true;

			HandleInputFieldKey(keyEvent);
			return false;
		}

		return HandleMouseEvent(keyEvent);
	}

	bool InputUI::OnCursorPosEvent(const CursorPosEvent& moveEvent)
	{
		if (currentStatePtr_ == nullptr)
			return true;

		auto& r = currentStatePtr_->GetRegistry();

		previousHovered = currentHovered;
		currentHovered = PickSelectable(glm::vec2{ moveEvent.xPos, moveEvent.yPos });
		if (currentHovered == entt::null)
			return true;

		if (previousHovered == currentHovered && KeyStateMap::GetInstance().IsKeyDown(Key::LeftMouseButton))
			return false;

		auto& rect = r.get<RectTransformComponent>(currentHovered);
		auto& selectable = r.get<SelectableComponent>(currentHovered);
		auto& render = r.get<RenderComponent>(currentHovered);

		render.color = selectable.highlightedColor;

		return false;
	}

	bool InputUI::OnCharEvent(const CharEvent& charEvent)
	{
		if (focusedInputField_ == entt::null)
			return false;

		auto& r = currentStatePtr_->GetRegistry();

		if (!r.valid(focusedInputField_))
			return false;

		auto& input = r.get<InputFieldComponent>(focusedInputField_);
		if (!input.isFocused)
			return false;

		// 영문 대소문자와 숫자만 허용
		const bool isValidChar =
			(charEvent.codepoint >= 'A' && charEvent.codepoint <= 'Z') ||
			(charEvent.codepoint >= 'a' && charEvent.codepoint <= 'z') ||
			(charEvent.codepoint >= '0' && charEvent.codepoint <= '9');

		if (!isValidChar)
			return false;

		// TextComponent가 있는 자식 Entity 찾기
		entt::entity textEntity = entt::null;
		if (r.all_of<HierarchyComponent>(focusedInputField_))
		{
			auto& hierarchy = r.get<HierarchyComponent>(focusedInputField_);

			for (auto child : hierarchy.children)
			{
				if (r.all_of<TextComponent>(child))
				{
					textEntity = child;
					break;
				}
			}
		}

		if (textEntity == entt::null)
			return false;

		auto& text = r.get<TextComponent>(textEntity);

		if (text.text.size() >= input.maxLength)
			return false;

		text.text += static_cast<char>(charEvent.codepoint);

		// 텍스트 변경에 따른 렌더링 갱신
		text.dirty = true;

		return true;
	}

	void InputUI::SetState(State* newState)
	{
		currentStatePtr_ = newState;
	}

	void InputUI::UpdateInputFocus(entt::entity target)
	{
		auto& r = currentStatePtr_->GetRegistry();

		if (focusedInputField_ != entt::null &&
			r.valid(focusedInputField_))
		{
			r.get<InputFieldComponent>(focusedInputField_).isFocused = false;
		}

		focusedInputField_ = entt::null;

		if (target != entt::null &&
			r.all_of<InputFieldComponent>(target))
		{
			focusedInputField_ = target;
			r.get<InputFieldComponent>(target).isFocused = true;
		}
	}

	bool InputUI::HandleMouseEvent(const KeyEvent& keyEvent)
	{
		auto& r = currentStatePtr_->GetRegistry();

		if (keyEvent.key == Key::LeftMouseButton &&
			keyEvent.event == InputEvent::Released)
			UpdateInputFocus(currentHovered);

		if (currentHovered == entt::null)
			return true;

		if (runMode_ != RunMode::Game)
			return false;

		if (!r.all_of<SelectableComponent, RenderComponent, MouseEventComponent>(currentHovered))
			return false;

		auto& selectable = r.get<SelectableComponent>(currentHovered);
		auto& render = r.get<RenderComponent>(currentHovered);
		auto& mouseEvent = r.get<MouseEventComponent>(currentHovered);

		if (keyEvent.event == InputEvent::Pressed)
		{
			pressed = currentHovered;
			render.color = selectable.pressedColor;
		}
		else if (keyEvent.event == InputEvent::Released)
		{
			if (pressed == currentHovered && mouseEvent.onClick)
				mouseEvent.onClick(MouseClickEvent{ currentHovered, &r });

			render.color = selectable.normalColor;
		}

		return false;
	}

	void InputUI::HandleInputFieldKey(const KeyEvent& keyEvent)
	{
		if (keyEvent.key != Key::BackSpace ||
			keyEvent.event != InputEvent::Pressed)
			return;

		auto& r = currentStatePtr_->GetRegistry();

		if (!r.valid(focusedInputField_))
		{
			focusedInputField_ = entt::null;
			return;
		}

		auto& hierarchy = r.get<HierarchyComponent>(focusedInputField_);
		for (auto child : hierarchy.children)
		{
			if (r.all_of<TextComponent>(child))
			{
				auto& text = r.get<TextComponent>(child);

				if (!text.text.empty())
				{
					text.text.pop_back();
					text.dirty = true;
				}
				break;
			}
		}

	}

	void InputUI::OnChangeRunMode(const tomato::ChangeRunModeEvent &modeEvent)
    {
        runMode_ = modeEvent.newMode;
    }

	bool InputUI::PointInRect(glm::vec2 point, glm::vec2 min, glm::vec2 max)
	{
		return
			point.x >= min.x &&
			point.x <= max.x &&
			point.y >= min.y &&
			point.y <= max.y;
	}

	entt::entity InputUI::PickSelectable(glm::vec2 point)
	{
		if (currentStatePtr_ == nullptr)
			return entt::null;

		auto& r = currentStatePtr_->GetRegistry();
		float windowHeight = Window::GetHeight();
		
		auto* uiCtx = r.ctx().find<UIContext>();
		if (uiCtx == nullptr)
			return entt::null;

		for (auto it = uiCtx->selectableList.begin(); it != uiCtx->selectableList.end(); ++it)
		{
			if (!r.all_of<ActiveTag>(*it)) continue;
			if (!r.all_of<SelectableComponent>(*it)) continue;

			auto& rect = r.get<RectTransformComponent>(*it);
			auto& button = r.get<SelectableComponent>(*it);
			auto& render = r.get<RenderComponent>(*it);

			if (button.interactable)
			{
				if (PointInRect(glm::vec2(point.x, windowHeight - point.y), rect.screenRect.min, rect.screenRect.max))
					return *it;
				else
					render.color = button.normalColor;
			}
		}

		return entt::null;
	}
}
