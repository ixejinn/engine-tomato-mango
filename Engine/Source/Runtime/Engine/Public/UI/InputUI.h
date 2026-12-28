#ifndef MANGO_INPUTUI_H
#define MANGO_INPUTUI_H

#include <entt/entt.hpp>
#include <glm/vec2.hpp>
#include "Input/InputEventsFwd.h"
#include "State/StateFwd.h"
#include "ECS/SystemFramework/SystemConstants.h"
#include "ECS/SystemFramework/SystemFrameworkEventFwd.h"

namespace tomato
{
	class InputUI
	{
	public:
        InputUI();

		bool OnKeyEvent(const KeyEvent& keyEvent);
		bool OnCursorPosEvent(const CursorPosEvent& moveEvent);
		bool OnCharEvent(const CharEvent& charEvent);

		void SetState(State* newState);

	private:
		void UpdateInputFocus(entt::entity target);
		bool HandleMouseEvent(const KeyEvent& keyEvent);
		void HandleInputFieldKey(const KeyEvent& keyEvent);
        void OnChangeRunMode(const ChangeRunModeEvent& modeEvent);

		bool PointInRect(glm::vec2 point, glm::vec2 min, glm::vec2 max);
		entt::entity PickSelectable(glm::vec2 point);

		// mouse
		entt::entity currentHovered{ entt::null };
		entt::entity previousHovered{ entt::null };
		entt::entity pressed{ entt::null };

		entt::entity focusedInputField_{ entt::null };

		State* currentStatePtr_{ nullptr };

        RunMode runMode_{RunMode::None};
	};
}


#endif // !MANGO_INPUTUI_H
