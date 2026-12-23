#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_keyboard.h>
#include <vector>
#include <set>
#include <bitset>
#include <algorithm>

#include <Window.h>

#include <glm/glm.hpp>

namespace KBT {
	struct KeyState {
		std::vector<SDL_Scancode> pressed, released, curr, prev;

		const std::vector<SDL_Scancode>& Held() const { return curr; };
		const std::vector<SDL_Scancode>& Pressed() const { return pressed; };
		const std::vector<SDL_Scancode>& Released() const { return released; };
	};

	class InputManager {
	public:
		InputManager(Window* window) : m_window(window) {};

		void BeginFrame();
		void ProcessEvent(const SDL_Event& e);
		void EndFrame();

		void Update();

		const bool IsKeyHeld(SDL_Scancode s) const { return std::binary_search(m_keys.curr.begin(), m_keys.curr.end(), s); };
		const bool IsKeyDown(SDL_Scancode s) const { return std::binary_search(m_keys.pressed.begin(), m_keys.pressed.end(), s); };
		const bool IsKeyReleased(SDL_Scancode s) const { return std::binary_search(m_keys.released.begin(), m_keys.released.end(), s); };

		const KeyState& Keys() const { return m_keys; };
		glm::vec2 MouseDelta() const { return m_mouseDelta; };
		float Wheel() const { return m_wheel; };

		bool MousePressed(int button) const { return (m_mouseCurr & ~m_mousePrev) & SDL_BUTTON_MASK(button); };
		bool MouseHeld(int button) const { return m_mouseCurr & SDL_BUTTON_MASK(button); };
		bool MouseReleased(int button) const { return (~m_mouseCurr & m_mousePrev) & SDL_BUTTON_MASK(button); };

		void SetMouseLocked(bool locked) { if (!m_window) return; m_window->SetMouseCaptured(locked); m_discardMotion = true; }
		bool MouseLocked() const { return m_window && m_window->MouseCaptured(); };

	private:
		KeyState m_keys;
		SDL_MouseButtonFlags m_mouseCurr = 0, m_mousePrev = 0;
		glm::vec2 m_mouseDelta{ 0.f };
		float m_wheel = 0.f;

		Window* m_window;
		bool m_discardMotion = false;
	};
}