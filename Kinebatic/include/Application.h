#pragma once

#include <Windows.h>
#include <Window.h>

#include <filesystem>
#include <Renderer/GraphicsContext.h>

#include <Core/TimeManager.h>
#include <Core/Input.h>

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
		VirtualFileSystem m_vfs;
		ResourceManager m_resourceManager;
		TimeManager m_timeManager;
		SceneManager m_sceneManager;
		InputManager m_inputManager;
		std::unique_ptr<GraphicsContext> m_renderer;

		std::filesystem::path basePath;
	};

	Application* CreateApplication();
}