#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_keyboard.h>

#include <array>
#include <unordered_map>
#include <functional>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>

#include <glm/glm.hpp>

namespace KBT {
	class InputManager;

	enum class ActionID : uint32_t {};

	constexpr ActionID MakeAction(std::string_view name) {
		uint32_t h = 2166136261u;
		for (char c : name) { h ^= static_cast<uint8_t>(c); h *= 16777619u; };
		return static_cast<ActionID>(h);
	}

	struct InputSource {
		enum class Type : uint8_t {
			None,
			Key,
			Mouse
		} Type = Type::None;
		int code = 0;
	};

	enum class MouseButton : uint8_t {
		Left = SDL_BUTTON_LEFT,
		Middle = SDL_BUTTON_MIDDLE,
		Right = SDL_BUTTON_RIGHT
	};

	enum class MouseAxis : uint8_t {
		Move,
		Wheel
	};

	enum class InputType {
		Press,
		Held,
		Release
	};

	struct ConsumedAction {
		ActionID action;
		InputType inputType;
		bool stillHeld = false;
		float heldTime = 0.f;
	};


	class ActionMapper {
	public:
		ActionID Declare(std::string_view name);
		std::string_view NameOf(ActionID id) const;

		void Bind(SDL_Scancode key, ActionID id, InputType type = InputType::Press);
		void Bind(MouseButton button, ActionID id, InputType type = InputType::Press);

		void BindAxis(ActionID id, SDL_Scancode key, glm::vec2 contribution);
		void BindAxis(ActionID id, MouseAxis source, glm::vec2 scale);

		void Unbind(SDL_Scancode key, ActionID id);

		void Update(const InputManager& input, float dt);

		void Consume(const std::function<bool(const ConsumedAction&)>& tryConsume);

		bool IsAxis(const ActionID id) const;
		glm::vec2 Value(ActionID id) const;

	private:
		struct Pending {
			ConsumedAction action;
			InputSource source;
			float sinceRelease = 0.f;
		};

		struct Binding {
			ActionID id;
			InputType type;
		};

		struct AxisBinding {
			ActionID id;
			enum class Source : uint8_t {
				Key,
				MouseMove,
				Wheel
			} source;
			int code;
			glm::vec2 amount;
		};

		struct AxisState { 
			glm::vec2 keys { 0.f }, mouse { 0.f };
			glm::vec2 Value() const {
				return glm::clamp(keys, glm::vec2(-1.f), glm::vec2(1.f)) + mouse;
			}
		};

		bool IsDown(const InputManager& in, const InputSource& s) const;
		void AddAxisBinding(const AxisBinding& b);

		std::unordered_map<ActionID, std::string> m_names;
		std::vector<Pending> m_pending;
		std::array<std::vector<Binding>, SDL_SCANCODE_COUNT> m_byKey;
		std::array<std::vector<Binding>, 6> m_byMouse;
		std::vector<AxisBinding> m_axisBindings;
		std::unordered_map<ActionID, AxisState> m_axisState;
		float m_bufferWindow = 0.15f;
	};
}