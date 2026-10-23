#include <Scene/SystemManager.h>
#include <algorithm>

namespace KBT {
	SystemManager::SystemManager()
	{

	}

	KBT::SystemManager::~SystemManager()
	{

	}

	void SystemManager::Update(TimeManager* time, entt::registry& reg)
	{
		for (auto& s : m_systems) {
			s->Update(time->DeltaTime(), reg);
		}
	}

	void SystemManager::AddSystem(std::unique_ptr<BaseSystem> system)
	{
		m_systems.push_back(std::move(system));
	}

	void SystemManager::RemoveSystem(std::type_index type)
	{
		m_systems.erase(
			std::remove_if(
				m_systems.begin(),
				m_systems.end(),
				[type](const auto& system) {
					return system->GetType() == type;
				}),
			m_systems.end()
		);
	}
}