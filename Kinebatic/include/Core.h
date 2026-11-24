#pragma once

namespace KBT {
	class ResourceManager;
	class TimeManager;
	class SceneManager;

	class Core {
	public:
		static ResourceManager& Resources() { return *s_resources; };
		static TimeManager& Time() { return *s_time; };
		static SceneManager& Scenes() { return *s_scenes; };

	private:
		friend class Application;
		static inline ResourceManager* s_resources = nullptr;
		static inline TimeManager* s_time = nullptr;
		static inline SceneManager* s_scenes = nullptr;
	};
}