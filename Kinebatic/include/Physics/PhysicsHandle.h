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

		/// <summary>
		/// Applies force to physics object
		/// </summary>
		/// <param name="force"></param>
		/// <returns></returns>
		PhysicsHandle& ApplyForce(glm::vec3 force);

		/// <summary>
		/// Applies impulse to physics object
		/// </summary>
		/// <param name="impulse"></param>
		/// <returns></returns>
		PhysicsHandle& ApplyImpulse(glm::vec3 impulse);

		/// <summary>
		/// Set's relative factor of gravity
		/// </summary>
		/// <param name="factor"></param>
		/// <returns></returns>
		PhysicsHandle& SetGravityFactor(float factor = 1.f);

		/// <summary>
		/// Moves kinematic physics objects
		/// </summary>
		/// <param name="targetPos"></param>
		/// <param name="deltaTime"></param>
		/// <returns></returns>
		PhysicsHandle& MoveKinematic(glm::vec3 targetPos, float deltaTime);

		/// <summary>
		/// Set's objects position in world
		/// </summary>
		/// <param name="pos"></param>
		/// <returns></returns>
		PhysicsHandle& SetWorldPosition(glm::vec3 pos);

		/// <summary>
		/// Returns world position, through an out vec3
		/// </summary>
		/// <param name="outPos"></param>
		/// <returns></returns>
		PhysicsHandle& GetWorldPosition(glm::vec3& outPos);

		/// <summary>
		/// Set's physics objects scale
		/// </summary>
		/// <param name="scale"></param>
		/// <returns></returns>
		PhysicsHandle& SetScale(glm::vec3 scale);

		/// <summary>
		/// Activates physics Object
		/// </summary>
		/// <returns></returns>
		PhysicsHandle& Activate();

		/// <summary>
		/// Deactivates physics Object
		/// </summary>
		/// <returns></returns>
		PhysicsHandle& Deactivate();

		/// <summary>
		/// Alters physics objects motion type
		/// </summary>
		/// <param name="motionType"></param>
		/// <returns></returns>
		PhysicsHandle& SetMotionType(JPH::EMotionType motionType);

		/// <summary>
		/// Set's physics objects linear velocity
		/// </summary>
		/// <param name="velocity"></param>
		/// <returns></returns>
		PhysicsHandle& SetLinearVelocity(glm::vec3 velocity);

		/// <summary>
		/// Returns physics objects linear velocity
		/// </summary>
		/// <param name="outVelocity"></param>
		/// <returns></returns>
		PhysicsHandle& GetLinearVelocity(glm::vec3 outVelocity);

	private:
		entt::entity m_entity;
		entt::registry& m_registry;
		JPH::BodyInterface& m_bi;
		PhysicsEngine* m_physics;
	};
}