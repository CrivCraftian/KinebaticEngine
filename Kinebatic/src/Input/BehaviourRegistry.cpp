#include <Input/BehaviourRegistry.h>

namespace KBT {
	void BehaviourRegistry::Register(BehaviourID id, BehaviourHandler h)
	{
		m_buttons.emplace(id, h);
	}

	void BehaviourRegistry::Register(BehaviourID id, BehaviourAxisHandler h)
	{
		m_axis.emplace(id, h);
	}

	BehaviourHandler BehaviourRegistry::Find(BehaviourID id) const
	{
		auto it = m_buttons.find(id);
		if (it == m_buttons.end()) return nullptr;

		return it->second;
	}

	BehaviourAxisHandler BehaviourRegistry::FindAxis(BehaviourID id) const
	{
		auto it = m_axis.find(id);
		if (it == m_axis.end()) return nullptr;

		return it->second;
	}
}