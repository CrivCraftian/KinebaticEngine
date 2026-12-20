#pragma once

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Collision/ObjectLayer.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Body/BodyActivationListener.h>
#include <Jolt/Physics/Body/BodyID.h>

#include <Physics/JoltLayers.h>

#include <glm/glm.hpp>

namespace KBT {
	struct Rigidbody3D {
		JPH::BodyID BodyID;
		JPH::EMotionType MotionType;
		JPH::ObjectLayer layer;

		Rigidbody3D(JPH::EMotionType type, JPH::ObjectLayer layer = KBT::Physics::Layers::MOVING)
			: MotionType(type), layer(layer) { };
	};

	enum class ColliderType {
		Box,
		Sphere,
		Capsule,
		Cylinder
	};

	struct Box {
		glm::vec3 halfExtents;
	};

	struct Sphere {
		float radius;
	};

	struct Capsule {
		float radius, height;
	};

	struct Cylinder {
		float halfHeight, radius;
	};

	struct Collider3D {
		ColliderType type;

		union {
			Box box;
			Sphere sphere;
			Capsule capsule;
			Cylinder cylinder;
		};

		float friction = 0.2f;
		float restitution = 0.f;

		Collider3D() : type(ColliderType::Box) { box.halfExtents = glm::vec3(0.5f, 0.5f, 0.5f); };

		Collider3D(ColliderType type, float a = 0.f, float b = 0.f, float c = 0.f, float friction = 0.2f, float restitution = 0.f) : type(type), friction(friction), restitution(restitution) {
			switch (type) {
			case ColliderType::Box:
				box.halfExtents = glm::vec3(a, b, c);
				break;
			case ColliderType::Sphere:
				sphere.radius = a;
				break;
			case ColliderType::Capsule:
				capsule.radius = a;
				capsule.height = b;
				break;
			case ColliderType::Cylinder:
				cylinder.radius = a;
				cylinder.halfHeight = b;
				break;
			}
		}
	};
}