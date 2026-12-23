#include <Core/Input.h>
#include <algorithm>
#include <iterator>

namespace KBT {
	void InputManager::BeginFrame()
	{
		m_mousePrev = m_mouseCurr;
		m_mouseDelta = { 0.f, 0.f };
		m_wheel = 0.f;
	}

	void InputManager::ProcessEvent(const SDL_Event& e)
	{
		switch (e.type) {
		case SDL_EVENT_MOUSE_MOTION:
			m_mouseDelta += glm::vec2(e.motion.xrel, e.motion.yrel);
			break;

		case SDL_EVENT_MOUSE_WHEEL:
			m_wheel += e.wheel.y;
			break;

		case SDL_EVENT_MOUSE_BUTTON_DOWN:
			m_mouseCurr |= SDL_BUTTON_MASK(e.button.button);
			break;

		case SDL_EVENT_MOUSE_BUTTON_UP:
			m_mouseCurr &= ~SDL_BUTTON_MASK(e.button.button);
			break;
		}
	}

	void InputManager::EndFrame()
	{

	}

	void InputManager::Update()
	{
		std::swap(m_keys.prev, m_keys.curr);
		m_keys.curr.clear();

		int count = 0;
		const bool* state = SDL_GetKeyboardState(&count);
		for (int i = 0; i < count; ++i) {
			if (state[i]) {
				m_keys.curr.push_back(static_cast<SDL_Scancode>(i));
			}
		}

		m_keys.pressed.clear();
		m_keys.released.clear();

		std::set_difference(m_keys.curr.begin(), m_keys.curr.end(), m_keys.prev.begin(), m_keys.prev.end(), std::back_inserter(m_keys.pressed));
		std::set_difference(m_keys.prev.begin(), m_keys.prev.end(), m_keys.curr.begin(), m_keys.curr.end(), std::back_inserter(m_keys.released));

		if (m_discardMotion) {
			m_mouseDelta = { 0.f, 0.f };
			m_discardMotion = false;
		}
	}
}