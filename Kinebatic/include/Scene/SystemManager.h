#pragma once
#include <Macros.h>

#include <ECS/Systems/BaseSystem.h>

#include <Core/TimeManager.h>

#include <entt/entt.hpp>

#include <Scene/GameEnvironment.h>

namespace KBT {
	class SystemManager {
	public:
		DISABLE_COPY_AND_MOVE(SystemManager);

		SystemManager(GameEnvironment* gameContext) {};
		~SystemManager();

		void init(entt::registry& reg);
		void Update(TimeManager* time, entt::registry& reg);
		void End(entt::registry& reg);

		// Adds a passed in system
		void AddSystem(std::unique_ptr<BaseSystem> system);

		// Remove's system based off of type
		void RemoveSystem(std::type_index type);

		void SetGameContext(GameEnvironment* gameContext) { m_gameContext = gameContext; };
	private:
		std::vector<std::unique_ptr<BaseSystem>> m_systems;

		GameEnvironment* m_gameContext = nullptr;
	};
}