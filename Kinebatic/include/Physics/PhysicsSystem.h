#pragma once

#include <Physics/PhysicsEngine.h>

#include <ECS/Systems/BaseSystem.h>

#include <ECS/Transform.h>
#include <ECS/Physics.h>

namespace KBT::Physics {
	class PhysicsSystem : public BaseSystem {
	public:
		void init(entt::registry& reg) override;
		void Update(float deltaTime, entt::registry& reg) override;
		void end(entt::registry& reg) override;

	private:
		void SyncDynamicBodies(entt::registry& reg);

		// Generates Jolt body creation settings based off of physics components
		JPH::BodyCreationSettings GenBodySettings(const TransformComponent& transform, const Rigidbody3D& rb, JPH::RefConst<JPH::Shape> shape, const Collider3D& collider);
		
		// Adds body to jolt physics engine
		JPH::BodyID FinaliseBody(entt::entity e, JPH::BodyCreationSettings settings);

		JPH::BodyID CreateBodyFromCollider(entt::entity e, TransformComponent& transform, Rigidbody3D& rb, Collider3D& collider);

		// Hook function for applying logic when a rigidbody is added
		void OnRigidbodyAdded(entt::registry& reg, entt::entity entity);

		// Hook function for removing logic when a rigidbody is removed
		void OnRigidbodyRemoved(entt::registry& reg, entt::entity entity);
	};
}