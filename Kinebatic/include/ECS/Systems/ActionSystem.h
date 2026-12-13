#pragma once
#include <vector>

#include <ECS/Systems/BaseSystem.h>

namespace KBT {
	class ActionSystem : public BaseSystem {
	public:
		void Update(float deltaTime, entt::registry& reg);

	private:
		std::vector<entt::entity> m_actionTemp;
	};
}