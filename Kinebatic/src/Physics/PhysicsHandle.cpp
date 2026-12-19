#include <Physics/PhysicsHandle.h>

#include <Physics/PhysicsEngine.h>

#include <ECS/Physics.h>
#include <ECS/Transform.h>

namespace KBT::Physics {
	PhysicsHandle& PhysicsHandle::ApplyForce(glm::vec3 force)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid() || rb->MotionType != JPH::EMotionType::Dynamic) return *this;
		m_bi.AddForce(rb->BodyID, { force.x, force.y, force.z });
		return *this;
	}

	PhysicsHandle& PhysicsHandle::ApplyImpulse(glm::vec3 impulse)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid() || rb->MotionType != JPH::EMotionType::Dynamic) return *this;
		m_bi.AddImpulse(rb->BodyID, { impulse.x, impulse.y, impulse.z });
		return *this;
	}

	PhysicsHandle& PhysicsHandle::SetGravityFactor(float factor)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid()) return *this;
		m_bi.SetGravityFactor(rb->BodyID, factor);
		return *this;
	}

	PhysicsHandle& PhysicsHandle::MoveKinematic(glm::vec3 targetPos, float deltaTime)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid() || rb->MotionType != JPH::EMotionType::Kinematic) return *this;
		m_bi.MoveKinematic(rb->BodyID, {targetPos.x, targetPos.y, targetPos.z}, m_bi.GetRotation(rb->BodyID), deltaTime);
		return *this;
	}

	PhysicsHandle& PhysicsHandle::SetWorldPosition(glm::vec3 pos)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		JPH::RVec3 jpos = { pos.x, pos.y, pos.z };

		if (!rb || rb->BodyID.IsInvalid()) { 
			auto* transform = m_registry.try_get<TransformComponent>(m_entity);
			if (transform) transform->Translation = pos;
			return *this;
		}

		auto transform = m_registry.try_get<TransformComponent>(m_entity);

		if (transform) transform->Translation = pos;

		if (rb->MotionType == JPH::EMotionType::Dynamic || rb->MotionType == JPH::EMotionType::Kinematic) {
			m_bi.SetPositionAndRotation(rb->BodyID, jpos, m_bi.GetRotation(rb->BodyID), JPH::EActivation::Activate);
		}
		else if (rb->MotionType == JPH::EMotionType::Static) {
			m_bi.SetPosition(rb->BodyID, jpos, JPH::EActivation::DontActivate);
		}

		return *this;
	}

	PhysicsHandle& PhysicsHandle::GetWorldPosition(glm::vec3& outPos)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid()) return *this;
		auto vel = m_bi.GetWorldTransform(rb->BodyID).GetTranslation();
		outPos = glm::vec3(vel.GetX(), vel.GetY(), vel.GetZ());
		return *this;
	}

	PhysicsHandle& PhysicsHandle::SetScale(glm::vec3 scale)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid()) return *this;
		auto* collider = m_registry.try_get<Collider3D>(m_entity);
		if (!collider) return *this;
		switch (collider->type) {
		case ColliderType::Box:
		{
			JPH::BoxShapeSettings settings({ scale.x, scale.y, scale.z });
			auto result = settings.Create();
			if (result.IsValid()) {
				m_bi.SetShape(rb->BodyID, result.Get(), false, JPH::EActivation::Activate);
			}
			break;
		}
		case ColliderType::Sphere:
		{
			JPH::SphereShapeSettings settings(scale.x);
			auto result = settings.Create();
			if (result.IsValid()) {
				m_bi.SetShape(rb->BodyID, result.Get(), false, JPH::EActivation::Activate);
			}
			break;
		}
		case ColliderType::Cylinder:
		{
			JPH::CylinderShapeSettings settings(scale.x, scale.y);
			auto result = settings.Create();
			if (result.IsValid()) {
				m_bi.SetShape(rb->BodyID, result.Get(), false, JPH::EActivation::Activate);
			}
			break;
		}
		case ColliderType::Capsule:
		{
			JPH::CapsuleShapeSettings settings(scale.x, scale.y);
			auto result = settings.Create();
			if (result.IsValid()) {
				m_bi.SetShape(rb->BodyID, result.Get(), false, JPH::EActivation::Activate);
			}
			break;
		}
		}
		return *this;
	}

	PhysicsHandle& PhysicsHandle::Activate()
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid()) return *this;
		m_bi.ActivateBody(rb->BodyID);
		return *this;
	}

	PhysicsHandle& PhysicsHandle::Deactivate()
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid()) return *this;
		m_bi.DeactivateBody(rb->BodyID);
		return *this;
	}

	PhysicsHandle& PhysicsHandle::SetMotionType(JPH::EMotionType motionType)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid()) return *this;
		m_bi.SetMotionType(rb->BodyID, motionType, motionType == JPH::EMotionType::Static ? JPH::EActivation::DontActivate : JPH::EActivation::Activate);
		rb->MotionType = motionType;
		return *this;
	}

	PhysicsHandle& PhysicsHandle::SetLinearVelocity(glm::vec3 velocity)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid()) return *this;
		m_bi.SetLinearVelocity(rb->BodyID, { velocity.x, velocity.y, velocity.z });
		return *this;
	}

	PhysicsHandle& PhysicsHandle::GetLinearVelocity(glm::vec3 outVelocity)
	{
		auto* rb = m_registry.try_get<Rigidbody3D>(m_entity);
		if (!rb || rb->BodyID.IsInvalid()) return *this;
		auto vel = m_bi.GetLinearVelocity(rb->BodyID);
		outVelocity = glm::vec3(vel.GetX(), vel.GetY(), vel.GetZ());
		return *this;
	}
}