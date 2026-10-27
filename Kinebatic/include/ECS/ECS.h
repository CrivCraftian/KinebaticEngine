#pragma once
#include <entt/entt.hpp>

namespace KBT {
	class ECS {
	public:
		ECS() = default;
		~ECS() = default;

		static entt::entity CreateEntity(entt::registry& reg);
	};
}