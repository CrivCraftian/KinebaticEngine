#pragma once

#include <Input/BehaviourTypes.h>
#include <vector>

namespace KBT {
	struct ActionListener {
		struct Entry {
			ActionID action;
			BehaviourID behaviour;
		};

		std::vector<Entry> entries;
	};
}