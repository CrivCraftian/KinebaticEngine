#pragma once

#include <Windows.h>
#include <Window.h>

#include <filesystem>
#include <Renderer/GraphicsContext.h>

#include <Core/TimeManager.h>

#include <Scene/SceneManager.h>

#include <Resources/ResourceManager.h>
#include <Filesystem/VirtualFileSystem.h>

#include <memory>

namespace KBT {
	struct ApplicationDescription {
		std::string Title;
	};

	class Application {
	public:
		Application();
		~Application();

		void init();
		void Run();

	protected:
		void AddScene(std::unique_ptr<Scene> Scene);

	private:
		int screenWidth = 1920;
		int screenHeight = 1080;

		Window m_window;
		TimeManager m_timeManager;
		SceneManager m_sceneManager;
		std::unique_ptr<GraphicsContext> renderer;
		ResourceManager m_resourceManager;
		VirtualFileSystem m_vfs;

		std::filesystem::path basePath;
	};

	Application* CreateApplication();
}