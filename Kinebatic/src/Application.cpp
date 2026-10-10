#include <Application.h>
#include <Window.h>

namespace KBT {
	Application::Application() : m_window("Kinebatic Engine", &Application::MessageHandlerThunk, this, 1920, 1080, false) {

	}

	Application::~Application() {

	}

	void Application::Run() {
		MSG message{};

		while (true) {
			const BOOL result = GetMessage(&message, nullptr, 0, 0);

			if (result == -1) {
				break;
			}

			if (result == 0) {
				break;
			}

			TranslateMessage(&message);
			DispatchMessage(&message);
		}
	}

	LRESULT Application::MessageHandlerThunk(void* context, HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		auto* app = static_cast<Application*>(context);

		return app->MessageHandler(
			hwnd, message, wParam, lParam);
	}

	LRESULT Application::MessageHandler(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		switch (message) {
		case WM_KEYDOWN:
			// Handle key presses here.
			return 0;

		case WM_KEYUP:
			// Handle key releases here.
			return 0;

		case WM_SIZE:
			// Handle window resizing here.
			break;
		}

		return DefWindowProc(hwnd, message, wParam, lParam);
	}
}