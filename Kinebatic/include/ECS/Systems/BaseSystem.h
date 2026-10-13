#pragma once
#include <entt/entt.hpp>

namespace KBT::ECS {
	class BaseSystem {
	public:
		virtual void init(entt::registry& reg) {};
		virtual void end() {};

		virtual void Update() = 0;
	};
}