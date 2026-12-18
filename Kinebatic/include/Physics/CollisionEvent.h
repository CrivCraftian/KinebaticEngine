#pragma once

#include <Jolt/Jolt.h>
#include <entt/entt.hpp>

namespace KBT::Physics {
	struct CollisionEvent {
		entt::entity a;
		entt::entity b;
		JPH::Vec3 normal;
		float penetrationDepth;
		bool suppressPhysicsResponse = false;
	};
}