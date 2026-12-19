#include <Core/TimeManager.h>

namespace KBT {
	TimeManager::TimeManager()
		: m_previousTime(Clock::now())
	{
	}
	void TimeManager::Update()
	{
		const auto currentFrame = Clock::now();

		m_deltaTime = std::chrono::duration<float>(
			currentFrame - m_previousTime
		).count();

		m_previousTime = currentFrame;
	}

	const float& TimeManager::DeltaTime()
	{
		return m_deltaTime;
	}
}