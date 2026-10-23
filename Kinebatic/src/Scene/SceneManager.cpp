#include <Scene/SceneManager.h>

namespace KBT {
	SceneManager::SceneManager()
	{
	}
	SceneManager::~SceneManager()
	{
	}
	void SceneManager::Update(TimeManager* time)
	{
		if (m_changeRequest.first) {
			if (p_activeScene) {
				p_activeScene->End();
			}

			p_activeScene = m_scenes[m_changeRequest.second].get();
			p_activeScene->Init();

			m_changeRequest = { false, -1 };
		}

		if (p_activeScene) {
			p_activeScene->Update(time);
		}
	}

	void SceneManager::AddScene(std::unique_ptr<Scene> scene)
	{
		m_scenes.push_back(std::move(scene));
	}

	void SceneManager::LoadScene(int index)
	{
		if (index > m_scenes.size() || index < 0) {
			return;
		}

		m_changeRequest = { true, index };
	}
}