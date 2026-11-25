#pragma once

// A more global access to engine systems
// Not truly global but perhaps not the best approach
// Although very useful for commonly used systems
namespace KBT {
	class ResourceManager;
	class TimeManager;
	class SceneManager;
	class GraphicsContext;

	class Core {
	public:
		static ResourceManager& Resources() { return *s_resources; };
		static TimeManager& Time() { return *s_time; };
		static SceneManager& Scenes() { return *s_scenes; };
		static GraphicsContext& Graphics() { return *s_graphics; };

	private:
		friend class Application;
		static inline ResourceManager* s_resources = nullptr;
		static inline TimeManager* s_time = nullptr;
		static inline SceneManager* s_scenes = nullptr;
		static inline GraphicsContext* s_graphics = nullptr;
	};
}