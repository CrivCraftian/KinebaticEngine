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

		JPH::BodyCreationSettings GenBodySettings(const TransformComponent& transform, const Rigidbody3D& rb, JPH::RefConst<JPH::Shape> shape, const Collider3D& collider);
		JPH::BodyID FinaliseBody(entt::entity e, JPH::BodyCreationSettings settings);
		JPH::BodyID CreateBodyFromCollider(entt::entity e, TransformComponent& transform, Rigidbody3D& rb, Collider3D& collider);

		void OnRigidbodyAdded(entt::registry& reg, entt::entity entity);

		void OnRigidbodyRemoved(entt::registry& reg, entt::entity entity);
	};
}