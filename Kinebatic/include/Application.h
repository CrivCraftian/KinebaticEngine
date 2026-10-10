#pragma once

#include <Windows.h>
#include <Window.h>

namespace KBT {
	class Application {
	public:
		Application();
		~Application();

		void Run();

	private:
		static LRESULT MessageHandlerThunk(
			void* context, HWND hwnd, UINT message,
			WPARAM wParam, LPARAM lParam);

		LRESULT MessageHandler(
			HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

		Window m_window;
	};

	Application* CreateApplication();
}