#include <GLFW/glfw3.h>
#include "Services/Input.h"
#include "Services/Window.h"
#include "Input/KeyStateMap.h"
#include "Simulation/Tick/TickClock.h"
#include "Utils/Logger.h"

namespace tomato
{
    Input::Input(Window& window)
    {
        auto* windowHandle = window.GetHandle();
        glfwSetKeyCallback(windowHandle, OnKeyEvent);
        glfwSetMouseButtonCallback(windowHandle, OnMouseButtonEvent);
        glfwSetCursorPosCallback(windowHandle, OnCursorPosEvent);
        glfwSetCharCallback(windowHandle, OnCharEvent);
    }

    void Input::OnKeyEvent(GLFWwindow* window, int key, int scancode, int action, int mods)
    {
        const Key k = ToEngineKey(key);
        const auto inputEvent = ToInputEvent(action);
        if (!inputEvent.has_value())
        {
            TMT_WARN << "InputEvent of " << static_cast<int>(k) << " is invalid";
            return;
        }

        auto* winData = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        auto* input = winData->input;

        const float v = (inputEvent.value() == InputEvent::Released) ? 0.0f : 1.0f;

        const KeyEvent keyEvent{k, inputEvent.value(), v};
        if (inputEvent.value() == InputEvent::Released)
            input->keySignal_.Publish(keyEvent);                           // Released 이벤트는 모두에게 보냄
        else
            input->keySignal_.Collect(input->collector_, keyEvent);    // 에디터-UI-게임 순으로 입력 우선 소비
    }

    void Input::OnMouseButtonEvent(GLFWwindow* window, int button, int action, int mods)
    {
        Key k = ToEngineKey(button);
        const auto inputEvent = ToInputEvent(action);

        if (!inputEvent.has_value())
        {
            TMT_WARN << "InputEvent of " << static_cast<int>(k) << " is invalid";
            return;
        }

        auto* winData = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        auto* input = winData->input;

        double xPos(0), yPos(0);
        glfwGetCursorPos(window, &xPos, &yPos);

        const float v = (inputEvent.value() == InputEvent::Released) ? 0.0f : 1.0f;

        const KeyEvent keyEvent{k, inputEvent.value(), v};
        if (inputEvent.value() == InputEvent::Released)
            input->keySignal_.Publish(keyEvent);
        else
            input->keySignal_.Collect(input->collector_, keyEvent);

    }

    void Input::OnCursorPosEvent(GLFWwindow* window, double xpos, double ypos)
    {
        auto* winData = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        auto* input = winData->input;

        input->cursorSignal_.Publish(
            CursorPosEvent{static_cast<float>(xpos), static_cast<float>(ypos)});
    }

    void Input::OnCharEvent(GLFWwindow* window, unsigned int codepoint)
    {
        auto* winData = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        auto* input = winData->input;

        input->charSignal_.Publish(CharEvent(codepoint));
    }

    Key Input::ToEngineKey(const int glfwKey)
    {
        switch (glfwKey)
        {
        case GLFW_MOUSE_BUTTON_LEFT:
            return Key::LeftMouseButton;
        case GLFW_MOUSE_BUTTON_RIGHT:
            return Key::RightMouseButton;
        case GLFW_MOUSE_BUTTON_MIDDLE:
            return Key::MiddleMouseButton;

        case GLFW_KEY_ESCAPE:
            return Key::Escape;
        case GLFW_KEY_SPACE:
            return Key::SpaceBar;
        case GLFW_KEY_BACKSPACE:
            return Key::BackSpace;

        case GLFW_KEY_LEFT:
            return Key::Left;
        case GLFW_KEY_UP:
            return Key::Up;
        case GLFW_KEY_RIGHT:
            return Key::Right;
        case GLFW_KEY_DOWN:
            return Key::Down;

        case GLFW_KEY_0:
            return Key::K_0;
        case GLFW_KEY_1:
            return Key::K_1;
        case GLFW_KEY_2:
            return Key::K_2;
        case GLFW_KEY_3:
            return Key::K_3;
        case GLFW_KEY_4:
            return Key::K_4;
        case GLFW_KEY_5:
            return Key::K_5;
        case GLFW_KEY_6:
            return Key::K_6;
        case GLFW_KEY_7:
            return Key::K_7;
        case GLFW_KEY_8:
            return Key::K_8;
        case GLFW_KEY_9:
            return Key::K_9;

        case GLFW_KEY_A:
            return Key::A;
        case GLFW_KEY_B:
            return Key::B;
        case GLFW_KEY_C:
            return Key::C;
        case GLFW_KEY_D:
            return Key::D;
        case GLFW_KEY_E:
            return Key::E;
        case GLFW_KEY_F:
            return Key::F;
        case GLFW_KEY_G:
            return Key::G;
        case GLFW_KEY_H:
            return Key::H;
        case GLFW_KEY_I:
            return Key::I;
        case GLFW_KEY_J:
            return Key::J;
        case GLFW_KEY_K:
            return Key::K;
        case GLFW_KEY_L:
            return Key::L;
        case GLFW_KEY_M:
            return Key::M;
        case GLFW_KEY_N:
            return Key::N;
        case GLFW_KEY_O:
            return Key::O;
        case GLFW_KEY_P:
            return Key::P;
        case GLFW_KEY_Q:
            return Key::Q;
        case GLFW_KEY_R:
            return Key::R;
        case GLFW_KEY_S:
            return Key::S;
        case GLFW_KEY_T:
            return Key::T;
        case GLFW_KEY_U:
            return Key::U;
        case GLFW_KEY_V:
            return Key::V;
        case GLFW_KEY_W:
            return Key::W;
        case GLFW_KEY_X:
            return Key::X;
        case GLFW_KEY_Y:
            return Key::Y;
        case GLFW_KEY_Z:
            return Key::Z;

        case GLFW_KEY_KP_0:
            return Key::KP_0;
        case GLFW_KEY_KP_1:
            return Key::KP_1;
        case GLFW_KEY_KP_2:
            return Key::KP_2;
        case GLFW_KEY_KP_3:
            return Key::KP_3;
        case GLFW_KEY_KP_4:
            return Key::KP_4;
        case GLFW_KEY_KP_5:
            return Key::KP_5;
        case GLFW_KEY_KP_6:
            return Key::KP_6;
        case GLFW_KEY_KP_7:
            return Key::KP_7;
        case GLFW_KEY_KP_8:
            return Key::KP_8;
        case GLFW_KEY_KP_9:
            return Key::KP_9;

        default:
            return Key::UNKNOWN;
        }
    }

    std::optional<InputEvent> Input::ToInputEvent(const int glfwAction)
    {
        switch (glfwAction)
        {
        case GLFW_RELEASE:
            return InputEvent::Released;
        case GLFW_PRESS:
            return InputEvent::Pressed;
        case GLFW_REPEAT:
            return InputEvent::Repeat;
        default:
            return std::nullopt;
        }
    }
}
