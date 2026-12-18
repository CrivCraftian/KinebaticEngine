#pragma once

#include <Physics/PhysicsEngine.h>

#include <ECS/Systems/BaseSystem.h>

namespace KBT::Physics {
	class PhysicsSystem : public BaseSystem {
	public:
		void init(entt::registry& reg) override;
		void Update(float deltaTime, entt::registry& reg) override;
		void end(entt::registry& reg) override;
	};
}