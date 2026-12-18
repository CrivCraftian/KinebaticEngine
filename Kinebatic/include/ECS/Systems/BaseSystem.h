#pragma once
#include <entt/entt.hpp>

#include <typeindex>

#include <Scene/GameEnvironment.h>

namespace KBT {
	class BaseSystem {
	public:
		virtual void init(entt::registry& reg) {};
		virtual void end(entt::registry& reg) {};

		virtual void Update(float deltaTime, entt::registry& reg) = 0;

		std::type_index GetType() const { return typeid(*this); };

	protected:
		GameEnvironment* GameContext() { return m_gameContext; };

	private:
		friend class SystemManager;

		GameEnvironment* m_gameContext = nullptr;
	};
}