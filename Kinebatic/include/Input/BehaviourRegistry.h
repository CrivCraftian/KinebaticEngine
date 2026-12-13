#pragma once
#include <unordered_map>

#include <Input/BehaviourTypes.h>

namespace KBT {
	class BehaviourRegistry {
	public:
		void Register(BehaviourID id, BehaviourHandler h);

	private:
		friend class ActionSystem;
		BehaviourHandler Find(BehaviourID id) const;
		std::unordered_map<BehaviourID, BehaviourHandler> m_table;
	};
}