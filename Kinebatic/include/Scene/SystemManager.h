#pragma once
#include <Core.h>

namespace KBT::Scene
{
	enum class SystemPriority {
		PREUPDATE = 0,
		UPDATE = 100,
		POSTUPDATE = 200
	};

	class SystemManager {
	public:
		DISABLE_COPY_AND_MOVE(SystemManager);

		SystemManager();
		~SystemManager();


	};
}