#pragma once

#include <Windows.h>
#include <Window.h>
#include <Renderer/GraphicsContext.h>

#include <Core/TimeManager.h>

#include <Scene/SceneManager.h>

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

		static LRESULT MessageHandlerThunk(
			void* context, HWND hwnd, UINT message,
			WPARAM wParam, LPARAM lParam);

		LRESULT MessageHandler(
			HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

		Window m_window;
		TimeManager m_timeManager;

		SceneManager m_sceneManager;

		std::unique_ptr<GraphicsContext> renderer;

	};

	Application* CreateApplication();
}