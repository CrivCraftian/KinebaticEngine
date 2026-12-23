#include <Physics/PhysicsSystem.h>
#include <Core.h>

namespace KBT::Physics {
	void PhysicsSystem::init(entt::registry& reg)
	{
		reg.on_destroy<Rigidbody3D>().connect<&PhysicsSystem::OnRigidbodyRemoved>(this);
		reg.on_construct<Rigidbody3D>().connect<&PhysicsSystem::OnRigidbodyAdded>(this);
	}

	void PhysicsSystem::Update(float deltaTime, entt::registry& reg)
	{
		Core::Physics().Update(&Core::Time());
		SyncDynamicBodies(reg);
		Core::Physics().m_ContactListener.ProcessEvents(reg);
	}

	void PhysicsSystem::end(entt::registry& reg)
	{
		reg.on_destroy<Rigidbody3D>().disconnect<&PhysicsSystem::OnRigidbodyRemoved>(this);
		reg.on_construct<Rigidbody3D>().disconnect<&PhysicsSystem::OnRigidbodyAdded>(this);

		Core::Physics().Clear();
	}

	void PhysicsSystem::SyncDynamicBodies(entt::registry& reg)
	{
		auto view = reg.view<TransformComponent, Rigidbody3D>();

		for (auto entity : view) {
			auto& transform = view.get<TransformComponent>(entity);
			auto& rb = view.get<Rigidbody3D>(entity);

			if (rb.MotionType == JPH::EMotionType::Static) continue;
			if (rb.BodyID.IsInvalid()) continue;

			const JPH::BodyInterface& bi = Core::Physics().m_PhysicsSystem->GetBodyInterface();
			JPH::RVec3 pos = bi.GetCenterOfMassPosition(rb.BodyID);
			JPH::Quat rot = bi.GetRotation(rb.BodyID);

			transform.Translation = glm::vec3(pos.GetX(), pos.GetY(), pos.GetZ());
			transform.Rotation = glm::quat(rot.GetW(), rot.GetX(), rot.GetY(), rot.GetZ());
		}
	}

	JPH::BodyCreationSettings PhysicsSystem::GenBodySettings(
		const TransformComponent& transform,
		const Rigidbody3D& rb,
		JPH::RefConst<JPH::Shape> shape,
		const Collider3D& collider)
	{
		JPH::RVec3 position(
			transform.Translation.x,
			transform.Translation.y,
			transform.Translation.z
		);

		JPH::Quat rotation(
			transform.Rotation.x,
			transform.Rotation.y,
			transform.Rotation.z,
			transform.Rotation.w
		);

		JPH::BodyCreationSettings settings(
			shape,
			position,
			rotation,
			rb.MotionType,
			rb.layer
		);

		settings.mFriction = collider.friction;
		settings.mRestitution = collider.restitution;

		if (rb.MotionType != JPH::EMotionType::Static) {
			settings.mOverrideMassProperties = JPH::EOverrideMassProperties::CalculateMassAndInertia;
		}

		return settings;
	}

	JPH::BodyID PhysicsSystem::FinaliseBody(entt::entity e, JPH::BodyCreationSettings settings)
	{
		JPH::BodyInterface& bodyinterface = Core::Physics().m_PhysicsSystem->GetBodyInterface();

		JPH::Body* body = bodyinterface.CreateBody(settings);

		if (body == nullptr) {
			KBT_WARN("Failed to create physics body!");
			return JPH::BodyID();
		}

		body->SetUserData(static_cast<uint64_t>(e));

		JPH::BodyID id = body->GetID();
		bodyinterface.AddBody(id, JPH::EActivation::Activate);
		return id;
	}

	JPH::BodyID PhysicsSystem::CreateBodyFromCollider(entt::entity e, TransformComponent& transform, Rigidbody3D& rb, Collider3D& collider)
	{
		JPH::RefConst<JPH::Shape> shape;

		switch (collider.type) {
		case ColliderType::Box:
		{
			shape = new JPH::BoxShape(
				JPH::Vec3(
					collider.box.halfExtents.x,
					collider.box.halfExtents.y,
					collider.box.halfExtents.z
				)
			);
			break;
		}
		case ColliderType::Sphere:
		{
			shape = new JPH::SphereShape(collider.sphere.radius);
			break;
		}
		case ColliderType::Capsule:
		{
			shape = new JPH::CapsuleShape(
				collider.capsule.height * 0.5f,
				collider.capsule.radius
			);
			break;
		}
		case ColliderType::Cylinder:
		{
			shape = new JPH::CylinderShape(
				collider.cylinder.halfHeight,
				collider.cylinder.radius
			);
			break;
		}
		}

		return FinaliseBody(
			e,
			GenBodySettings(transform, rb, shape, collider)
		);
	}

	void PhysicsSystem::OnRigidbodyAdded(entt::registry& reg, entt::entity entity)
	{
		assert(reg.all_of<TransformComponent>(entity) && "Rigidbody requires a transform component");
		auto& rb = reg.get<Rigidbody3D>(entity);

		if (!reg.any_of<Collider3D>(entity)) {
			auto& collider = reg.emplace<Collider3D>(entity);

			collider.type = ColliderType::Box;
			collider.box.halfExtents = glm::vec3(1.f);
		}

		auto& transform = reg.get<TransformComponent>(entity);
		auto& collider = reg.get<Collider3D>(entity);

		rb.BodyID = CreateBodyFromCollider(entity, transform, rb, collider);
	}

	void PhysicsSystem::OnRigidbodyRemoved(entt::registry& reg, entt::entity entity)
	{
		auto& rb = reg.get<Rigidbody3D>(entity);

		if (rb.BodyID.IsInvalid()) return;

		JPH::BodyInterface& bi = Core::Physics().m_PhysicsSystem->GetBodyInterface();
		bi.RemoveBody(rb.BodyID);
		bi.DestroyBody(rb.BodyID);
	}


}