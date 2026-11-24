#pragma once
#include <Macros.h>

#include <ECS/Systems/BaseSystem.h>

#include <Core/TimeManager.h>

#include <entt/entt.hpp>

namespace KBT {
	class SystemManager {
	public:
		DISABLE_COPY_AND_MOVE(SystemManager);

		SystemManager();
		~SystemManager();

		void Update(TimeManager* time, entt::registry& reg);

		void AddSystem(std::unique_ptr<BaseSystem> system);
		void RemoveSystem(std::type_index type);
	private:
		std::vector<std::unique_ptr<BaseSystem>> m_systems;
	};
}