#pragma once
#include <Input/BehaviourTypes.h>
#include <Core/Logger.h>

namespace ABT::Behaviours {
	inline bool playerJump(KBT::BehaviourContext& c) {
		KBT_INFO("It worked");

		return true;
	}
}