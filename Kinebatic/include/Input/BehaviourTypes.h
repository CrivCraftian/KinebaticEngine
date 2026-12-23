#pragma once
#include <cstdint>
#include <string_view>
#include <functional>

#include <entt/entt.hpp>
#include <glm/glm.hpp>

namespace KBT {
	class GameEnvironment;
	struct ConsumedAction;

	enum class BehaviourID : uint32_t {};

	// FNV - 1a
	constexpr BehaviourID MakeBehaviour(std::string_view name) {
		uint32_t h = 2166136261u;
		for (char c : name) { h ^= static_cast<uint8_t>(c); h *= 16777619u; };
		return static_cast<BehaviourID>(h);
	}

	/// <summary>
	/// Contains contextual information relating to binding
	/// </summary>
	struct BehaviourContext {
		entt::entity			self;
		const ConsumedAction&	action;
		entt::registry&			reg;
		GameEnvironment&		game;
	};

	/// <summary>
	/// Contains contextual information relating to axis binding
	/// </summary>
	struct BehaviourAxisContext {
		entt::entity			self;
		glm::vec2				value;
		float					dt;
		entt::registry&			reg;
		GameEnvironment&		game;
	};

	using BehaviourHandler = bool(*)(BehaviourContext&);
	using BehaviourAxisHandler = void(*)(BehaviourAxisContext&);
}