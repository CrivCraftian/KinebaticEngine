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

namespace KBT {
	class InputManager;

	enum class ActionID : uint32_t {};

	constexpr ActionID MakeAction(std::string_view name) {
		uint32_t h = 2166136261u;
		for (char c : name) { h ^= static_cast<uint8_t>(c); h *= 16777619u; };
		return static_cast<ActionID>(h);
	}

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
		void Unbind(SDL_Scancode key, ActionID id);

		void Update(const InputManager& input, float dt);

		void Consume(const std::function<bool(const ConsumedAction&)>& tryConsume);

	private:
		struct Pending {
			ConsumedAction action;
			SDL_Scancode key = SDL_SCANCODE_UNKNOWN;
			float sinceRelease = 0.f;
		};

		struct Binding {
			ActionID id;
			InputType type;
		};

		std::unordered_map<ActionID, std::string> m_names;
		std::vector<Pending> m_pending;
		std::array<std::vector<Binding>, SDL_SCANCODE_COUNT> m_byKey;
		float m_bufferWindow = 0.15f;
	};
}