#include <Utilities/EntityInitialisers.h>

namespace ABT {
	entt::entity CreateBox(entt::registry& reg, glm::vec3 halfextents, JPH::EMotionType motionType, JPH::ObjectLayer layer, float friction, float restitution)
	{
		entt::entity e = KBT::ECS::CreateEntity(reg);
		reg.emplace<KBT::TransformComponent>(e);
		reg.emplace<KBT::Collider3D>(e, KBT::ColliderType::Box, halfextents.x, halfextents.y, halfextents.z, friction, restitution);
		reg.emplace<KBT::Rigidbody3D>(e, motionType, layer);
		return e;
	}
	entt::entity CreateSphere(entt::registry& reg, float radius, JPH::EMotionType motionType, JPH::ObjectLayer layer, float friction, float restitution)
	{
		entt::entity e = KBT::ECS::CreateEntity(reg);
		reg.emplace<KBT::TransformComponent>(e);
		reg.emplace<KBT::Collider3D>(e, KBT::ColliderType::Sphere, radius, 0.f, 0.f, friction, restitution);
		reg.emplace<KBT::Rigidbody3D>(e, motionType, layer);
		return e;
	}
	entt::entity CreateCapsule(entt::registry& reg, float height, float radius, JPH::EMotionType motionType, JPH::ObjectLayer layer, float friction, float restitution)
	{
		entt::entity e = KBT::ECS::CreateEntity(reg);
		reg.emplace<KBT::TransformComponent>(e);
		reg.emplace<KBT::Collider3D>(e, KBT::ColliderType::Capsule, radius, height, 0.f, friction, restitution);
		reg.emplace<KBT::Rigidbody3D>(e, motionType, layer);
		return e;
	}
	entt::entity CreateCylinder(entt::registry& reg, float radius, float halfHeight, JPH::EMotionType motionType, JPH::ObjectLayer layer, float friction, float restitution)
	{
		entt::entity e = KBT::ECS::CreateEntity(reg);
		reg.emplace<KBT::TransformComponent>(e);
		reg.emplace<KBT::Collider3D>(e, KBT::ColliderType::Cylinder, radius, halfHeight, 0.f, friction, restitution);
		reg.emplace<KBT::Rigidbody3D>(e, motionType, layer);
		return e;
	}
}