#pragma once
#include <Input/BehaviourTypes.h>
#include <Core/Logger.h>

#include <string>

namespace ABT::Behaviours {
	inline constexpr float kMaxPitch = 1.55f;

	inline void cameraLook(KBT::BehaviourAxisContext& c) {
		auto* t = c.reg.try_get<KBT::TransformComponent>(c.self);
		if (!t) return;

		t->Rotation.y -= c.value.x;
		t->Rotation.x = std::clamp(t->Rotation.x - c.value.y, -kMaxPitch, kMaxPitch);

	}

	inline void cameraMove(KBT::BehaviourAxisContext& c) {
		auto* t = c.reg.try_get<KBT::TransformComponent>(c.self);
		if (!t) return;


	}

	inline bool playerJump(KBT::BehaviourContext& c) {
		KBT_INFO("It worked");

		return true;
	}
}