#pragma once
#include <Core.h>
#include <chrono>

namespace KBT {
	class TimeManager {
	public:
		DISABLE_COPY_AND_MOVE(TimeManager);

		const float& DeltaTime() {}

	private:
		bool m_stopped;
		uint64_t m_previousTime;
		float m_deltaTime;
		float m_totalTime;
	};
}