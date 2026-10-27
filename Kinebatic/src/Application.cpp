#include <Application.h>
#include <Window.h>
#include <Renderer/RendererFactory.h>

namespace KBT {
	Application::Application() : m_window("Kinebatic Engine", &Application::MessageHandlerThunk, this, screenWidth, screenHeight, false),
		m_timeManager(), 
		m_sceneManager() 
	{
		renderer = RendererFactory::Create(m_window);
	}

	Application::~Application() {

	}

	void Application::init()
	{
		m_sceneManager.LoadScene(0);
	}

	void Application::Run() {
		MSG message{};

		RendererConfig render_config{
			screenWidth,
			screenHeight,
			true,
			false,
			200.f,
			0.1f
		};

		renderer->Initialise(render_config);
		if (!renderer) {
			MessageBox(m_window.GetHandle(), "Could not initialise DirectX 11.", "Error", MB_OK);
			exit(EXIT_FAILURE);
		}

		while (message.message != WM_QUIT)
		{

			if (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
			{
				TranslateMessage(&message);
				DispatchMessage(&message);
			}
			else
			{
				m_timeManager.Update();
				
				renderer->BeginFrame(0.1f, 0.1f, 0.15f, 1.0f);
				
				// Scene Updates Go here
				m_sceneManager.Update(&m_timeManager);

				renderer->EndFrame();
			}
		}
	}

	void Application::AddScene(std::unique_ptr<Scene> Scene)
	{
		m_sceneManager.AddScene(std::move(Scene));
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