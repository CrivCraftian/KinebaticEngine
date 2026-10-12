#pragma once

#include <Windows.h>
#include <Window.h>
#include <Renderer/Renderer.h>

#include <memory>

namespace KBT {
	class Application {
	public:
		Application();
		~Application();

		void init();
		void Run();

	private:
		int screenWidth = 1920;
		int screenHeight = 1080;

		static LRESULT MessageHandlerThunk(
			void* context, HWND hwnd, UINT message,
			WPARAM wParam, LPARAM lParam);

		LRESULT MessageHandler(
			HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

		Window m_window;

		std::unique_ptr<Renderer> renderer;

	};

	Application* CreateApplication();
}