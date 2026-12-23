#include <Scene/SystemManager.h>
#include <algorithm>

namespace KBT {

	KBT::SystemManager::~SystemManager()
	{

	}

	void SystemManager::init(entt::registry& reg)
	{
		for (auto& s : m_systems) {
			s->init(reg);
		}
	}

	void SystemManager::Update(TimeManager* time, entt::registry& reg)
	{
		for (auto& s : m_systems) {
			s->Update(time->DeltaTime(), reg);
		}
	}

	void SystemManager::End(entt::registry& reg)
	{
		// Removes systems
		for (auto& s : m_systems) {
			s->end(reg);
		}
		m_systems.clear();
	}

	void SystemManager::AddSystem(std::unique_ptr<BaseSystem> system)
	{
		system->m_gameContext = m_gameContext;
		m_systems.push_back(std::move(system));
	}

	void SystemManager::RemoveSystem(std::type_index type)
	{
		// Removes system by type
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