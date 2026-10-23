#pragma once
#include <entt/entt.hpp>

#include <typeindex>

namespace KBT::ECS {
	class BaseSystem {
	public:
		virtual void init(entt::registry& reg) {};
		virtual void end() {};

		virtual void Update(float deltaTime, entt::registry& reg) = 0;

		std::type_index GetType() const { return typeid(*this); };
	};
}