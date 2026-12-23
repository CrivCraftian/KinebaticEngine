#pragma once
#include <Macros.h>

#include <Core/TimeManager.h>

#include <vector>
#include <memory>

#include <Scene/Scene.h>
#include <Scene/GameEnvironment.h>

namespace KBT {
	class SceneManager {
	public:
		SceneManager();
		~SceneManager();

		DISABLE_COPY_AND_MOVE(SceneManager);

		void Update(TimeManager* time);

		void AddScene(std::unique_ptr<Scene> scene);
		void LoadScene(int index);

		void Shutdown();

	private:
		std::vector<std::unique_ptr<Scene>> m_scenes;

		std::pair<bool, int> m_changeRequest;

		Scene* p_activeScene = nullptr;

		// Game layer outside of scene
		std::unique_ptr<GameEnvironment> m_gameEnvironment;
	};
}