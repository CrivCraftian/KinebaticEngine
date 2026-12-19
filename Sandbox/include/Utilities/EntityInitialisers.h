#pragma once

#include <ECS/ECS.h>
#include <ECS/Transform.h>
#include <ECS/Physics.h>

namespace ABT {
	entt::entity CreateBox(entt::registry& reg, glm::vec3 halfextents, JPH::EMotionType motionType, JPH::ObjectLayer layer);
	entt::entity CreateSphere(entt::registry& reg, float radius, JPH::EMotionType motionType, JPH::ObjectLayer layer);
	entt::entity CreateCapsule(entt::registry& reg, float height, float radius, JPH::EMotionType motionType, JPH::ObjectLayer layer);
	entt::entity CreateCylinder(entt::registry& reg, float radius, float halfHeight, JPH::EMotionType motionType, JPH::ObjectLayer layer);
}