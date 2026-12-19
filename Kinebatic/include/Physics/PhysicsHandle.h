#pragma once

#include <Jolt/Jolt.h>
#include <Jolt/Physics/PhysicsSystem.h>

#include <entt/entt.hpp>

#include <glm/glm.hpp>

namespace KBT::Physics {
	class PhysicsEngine;

	class PhysicsHandle {
	public:
		PhysicsHandle(entt::entity entity, entt::registry& reg, JPH::BodyInterface& bi, PhysicsEngine* physicsEngine)
			: m_entity(entity), m_registry(reg), m_bi(bi), m_physics(physicsEngine) {
		};

		PhysicsHandle& ApplyForce(glm::vec3 force);
		PhysicsHandle& ApplyImpulse(glm::vec3 impulse);

		PhysicsHandle& SetGravityFactor(float factor = 1.f);

		PhysicsHandle& MoveKinematic(glm::vec3 targetPos, float deltaTime);

		PhysicsHandle& SetWorldPosition(glm::vec3 pos);
		PhysicsHandle& GetWorldPosition(glm::vec3& outPos);

		PhysicsHandle& SetScale(glm::vec3 scale);

		PhysicsHandle& Activate();
		PhysicsHandle& Deactivate();

		PhysicsHandle& SetMotionType(JPH::EMotionType motionType);

		PhysicsHandle& SetLinearVelocity(glm::vec3 velocity);
		PhysicsHandle& GetLinearVelocity(glm::vec3 outVelocity);

	private:
		entt::entity m_entity;
		entt::registry& m_registry;
		JPH::BodyInterface& m_bi;
		PhysicsEngine* m_physics;
	};
}