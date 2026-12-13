#pragma once
#include <Core/TimeManager.h>

#include <Input/ActionMapper.h>
#include <Input/BehaviourRegistry.h>

namespace KBT {
	class GameEnvironment {
	public:
		void Update(TimeManager* time);

		ActionMapper& Action() { return m_actionMap; };
		BehaviourRegistry& Behaviour() { return m_behaviourReg; };

	private:
		ActionMapper m_actionMap;
		BehaviourRegistry m_behaviourReg;
	};
}