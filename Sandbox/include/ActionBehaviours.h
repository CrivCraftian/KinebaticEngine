#pragma once
#include <Input/BehaviourTypes.h>
#include <Core/Logger.h>
#include <Core.h>

#include <ECS/Transform.h>

#include <string>

namespace ABT::Behaviours {
	inline constexpr float kMoveSpeed = 6.f;
	inline constexpr float kMaxPitch = 1.55f;

	inline void cameraLook(KBT::BehaviourAxisContext& c) {
		auto* t = c.reg.try_get<KBT::TransformComponent>(c.self);
		if (!t) return;

		const glm::vec3 fwd = t->Rotation * glm::vec3(0.f, 0.f, -1.f);
		float yaw = std::atan2(-fwd.x, -fwd.z);
		float pitch = std::asin(std::clamp(fwd.y, -1.f, 1.f));

		yaw -= c.value.x;
		pitch = std::clamp(pitch - c.value.y, -kMaxPitch, kMaxPitch);

		t->Rotation = glm::angleAxis(yaw, glm::vec3(0.f, 1.f, 0.f))
			* glm::angleAxis(pitch, glm::vec3(1.f, 0.f, 0.f));
	}

	inline void cameraMove(KBT::BehaviourAxisContext& c) {
		auto* t = c.reg.try_get<KBT::TransformComponent>(c.self);
		if (!t) return;

		glm::vec2 move = c.value;
		if (glm::dot(move, move) > 1.f) move = glm::normalize(move);

		const glm::quat q(t->Rotation);
		const glm::vec3 forward = q * glm::vec3(0.f, 0.f, -1.f);
		const glm::vec3 right = q * glm::vec3(1.f, 0.f, 0.f);

		t->Translation += (right * move.x + forward * move.y) * kMoveSpeed * c.dt;
	}

	inline void cameraRise(KBT::BehaviourAxisContext& c)
	{
		if (auto* t = c.reg.try_get<KBT::TransformComponent>(c.self))
			t->Translation.y += c.value.y * kMoveSpeed * c.dt;
	}

	inline bool PushBall(KBT::BehaviourContext& c) {
		auto* rb = c.reg.try_get<KBT::Rigidbody3D>(c.self);
		if (!rb) return false;

		auto handler = KBT::Core::Physics().GetHandle(c.self, c.reg);
		handler.ApplyImpulse(glm::vec3(0.f, 0.f, 100.f + c.action.heldTime * 100.f));

		return true;
	}

	inline bool ReloadScene0(KBT::BehaviourContext& c) {
		KBT::Core::Scenes().LoadScene(0);
		return true;
	}
}