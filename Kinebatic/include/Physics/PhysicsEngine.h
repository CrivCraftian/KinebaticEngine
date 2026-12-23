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
#include <Jolt/Physics/Constraints/SixDOFConstraint.h>
#include <Jolt/Physics/Body/BodyLock.h>
#include <Jolt/Physics/Body/BodyLockMulti.h>

#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Collision/Shape/CylinderShape.h>
#include <Jolt/Physics/Collision/Shape/MeshShape.h>

#include <entt/entt.hpp>

#include <mutex>
#include <vector>
#include <algorithm>
#include <iostream>

#include <Core/TimeManager.h>
#include <Core/Logger.h>

#include <Physics/JoltLayers.h>
#include <Physics/CollisionEvent.h>

#include <Physics/PhysicsHandle.h>

#include <ECS/Physics.h>

JPH_SUPPRESS_WARNINGS

namespace KBT::Physics {
	class GameContactListener : public JPH::ContactListener {
	public:
		virtual JPH::ValidateResult OnContactValidate(const JPH::Body& inBody1, const JPH::Body& inBody2, JPH::RVec3Arg inBaseOffset, const JPH::CollideShapeResult& inCollisionResult) {
			return JPH::ValidateResult::AcceptAllContactsForThisBodyPair;
		}

		virtual void	OnContactAdded(const JPH::Body& body1, const JPH::Body& body2, const JPH::ContactManifold& manifold, JPH::ContactSettings& settings) override {
			std::lock_guard<std::mutex> lock(m_mutex);
			m_PendingEvents.push_back({
				.a = ToEntity(body1),
				.b = ToEntity(body2),
				.normal = manifold.mWorldSpaceNormal,
				.penetrationDepth = manifold.mPenetrationDepth
				});
		}

		virtual void	OnContactPersisted(const JPH::Body& inBody1, const JPH::Body& inBody2, const JPH::ContactManifold& inManifold, JPH::ContactSettings& ioSettings) override
		{

		}

		virtual void	OnContactRemoved(const JPH::SubShapeIDPair& inSubShapePair) override
		{

		}

		void ProcessEvents(entt::registry& registry) {
			std::lock_guard<std::mutex> lock(m_mutex);
			for (auto& event : m_PendingEvents) {
				fireCallback(registry, event.a, event.b, event);
				fireCallback(registry, event.b, event.a, event);
			}
			m_PendingEvents.clear();
		}

	private:
		std::vector<CollisionEvent> m_PendingEvents;
		std::mutex m_mutex;

		entt::entity ToEntity(const JPH::Body& body) {
			return static_cast<entt::entity>(body.GetUserData());
		}

		void fireCallback(entt::registry& registry, entt::entity self, entt::entity other, const CollisionEvent& event) {
			//if (registry.all_of<CollisionBehaviour>(self)) {
			//	CollisionDispatch::invoke(
			//		registry.get<CollisionBehaviour>(self).id,
			//		self,
			//		other,
			//		event,
			//		registry
			//	);
			//}
		}

	};

	class MyBodyActivationListener : public JPH::BodyActivationListener {
	public:
		virtual void OnBodyActivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData) override {

		}

		virtual void OnBodyDeactivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData) override {

		}
	};

	class PhysicsEngine {
	public:
		PhysicsEngine() : m_PhysicsSystem(nullptr), m_shutdown(false) {};
		~PhysicsEngine() { if (!m_shutdown) Shutdown(); };

		void Init();
		void Update(TimeManager* time);
		void Shutdown();

		PhysicsHandle GetHandle(entt::entity entity, entt::registry& reg);

		void Clear();

	private:
		friend class PhysicsSystem;

		JPH::TempAllocatorImpl* m_TempAllocator = nullptr;
		JPH::JobSystemThreadPool* m_JobSystem = nullptr;
		JPH::PhysicsSystem* m_PhysicsSystem;

		BPlayerInterfaceImpl broadPhaseLayerInterface;
		ObjectVsBroadPhaseLayerFilterImpl objectVsBroadPhaseLayerFilter;
		ObjectLayerPairFilterImpl objectLayerPairFilter;

		const JPH::uint cMaxBodies = 65536;
		const JPH::uint cMaxBodyMutexes = 0;
		const JPH::uint cMaxBodyPairs = 65536;
		const JPH::uint cMaxContactConstraints = 10240;

		GameContactListener m_ContactListener;
		MyBodyActivationListener m_BodyActivationListener;

		bool m_shutdown;
	};
}