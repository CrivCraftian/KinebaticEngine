#pragma once
#include <Macros.h>

#include <Core/TimeManager.h>

#include <vector>
#include <memory>

#include <Scene/Scene.h>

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