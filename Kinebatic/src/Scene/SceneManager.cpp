#include <Scene/SceneManager.h>
#include <Resources/ResourceManager.h>

namespace KBT {
	SceneManager::SceneManager()
	{
		m_gameEnvironment = std::make_unique<GameEnvironment>();
	}

	SceneManager::~SceneManager()
	{

	}

	void SceneManager::Update(TimeManager* time)
	{
		if (m_changeRequest.first) {
			// End old scene first
			if (p_activeScene) {
				p_activeScene->End();
				p_activeScene->m_Game = nullptr;
				p_activeScene->m_sceneManager = nullptr;
			}

			// Initialise new scene
			Core::Resources().BeginScene();
			p_activeScene = m_scenes[m_changeRequest.second].get();
			p_activeScene->SetSceneManager(this);
			p_activeScene->SetGameContext(m_gameEnvironment.get());
			p_activeScene->AddSystems();
			p_activeScene->Init();
			Core::Resources().EndScene();

			m_changeRequest = { false, -1 };
		}

		// Updates active scene
		if (p_activeScene) {
			m_gameEnvironment->Update(time);
			p_activeScene->Update(time);
		}
	}

	// Passes scene into manager
	void SceneManager::AddScene(std::unique_ptr<Scene> scene)
	{
		m_scenes.push_back(std::move(scene));
	}

	// Loads scene held at index
	// Scenes can be reloaded if configured correctly
	void SceneManager::LoadScene(int index)
	{
		if (index > m_scenes.size() || index < 0) {
			return;
		}

		m_changeRequest = { true, index };
	}

	// Shutdown called first, to avoid dangling references to engine systems
	void SceneManager::Shutdown()
	{
		if (p_activeScene) {
			p_activeScene->End();
			p_activeScene->m_Game = nullptr;
			p_activeScene->m_sceneManager = nullptr;
			p_activeScene = nullptr;
		}
	}
}