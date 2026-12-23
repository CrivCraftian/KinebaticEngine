#pragma once

#include <Input/BehaviourTypes.h>
#include <Core/Input.h>
#include <Core.h>

namespace KBT {
	inline void FreeMouse(KBT::BehaviourContext) {
		Core::Input().SetMouseLocked(!Core::Input().MouseLocked());
	}
}