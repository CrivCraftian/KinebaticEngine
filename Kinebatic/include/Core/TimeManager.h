#pragma once
#include <Macros.h>
#include <chrono>

namespace KBT {
	class TimeManager {
	public:
		TimeManager();
		DISABLE_COPY_AND_MOVE(TimeManager);

		void Update();
		const float& DeltaTime();

	private:
		using Clock = std::chrono::steady_clock;

		bool m_stopped;
		Clock::time_point m_previousTime;
		float m_deltaTime = 0.f;
		float m_totalTime;
	};
}