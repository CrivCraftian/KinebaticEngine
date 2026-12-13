#include <Input/BehaviourRegistry.h>

namespace KBT {
	void BehaviourRegistry::Register(BehaviourID id, BehaviourHandler h)
	{
		m_table.emplace(id, h);
	}

	BehaviourHandler BehaviourRegistry::Find(BehaviourID id) const
	{
		auto it = m_table.find(id);
		if (it == m_table.end()) return nullptr;

		return it->second;
	}
}