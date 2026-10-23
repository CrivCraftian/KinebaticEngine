#pragma once
#include <Core.h>

#include <Core/TimeManager.h>

#include <Scene/SystemManager.h>
#include <Scene/Scene.h>

#include <vector>
#include <memory>

namespace KBT {
	class SceneManager {
	public:
		SceneManager();
		~SceneManager();

		DISABLE_COPY_AND_MOVE(SceneManager);

		void Update(TimeManager* time);

		void AddScene(std::unique_ptr<Scene> scene);
		void LoadScene(int index);

	private:
		std::vector<std::unique_ptr<Scene>> m_scenes;

		std::pair<bool, int> m_changeRequest;

		Scene* p_activeScene = nullptr;
	};
}