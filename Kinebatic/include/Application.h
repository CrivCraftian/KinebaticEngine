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

#include <Physics/PhysicsEngine.h>

#include <memory>

#include <KBTSettings.h>

using namespace KBT::Physics;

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
		void OnResize(int w, int h);

		ApplicationSettings m_settings;
		Window m_window;
		VirtualFileSystem m_vfs;
		ResourceManager m_resourceManager;
		TimeManager m_timeManager;
		InputManager m_inputManager;
		KBT::Physics::PhysicsEngine m_physics;
		std::unique_ptr<GraphicsContext> m_renderer;
		SceneManager m_sceneManager;

		std::filesystem::path basePath;
	};

	Application* CreateApplication();
}