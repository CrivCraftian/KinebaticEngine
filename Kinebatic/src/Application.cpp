#include <Application.h>
#include <Window.h>
#include <Renderer/RendererFactory.h>

#include <Filesystem/DiskFileSystem.h>

namespace KBT {
	Application::Application() : m_window("Kinebatic Engine", screenWidth, screenHeight, false),
		m_timeManager(), 
		m_sceneManager() 
	{
		basePath = SDL_GetBasePath();

		m_vfs.Mount("gfx", std::make_unique<DiskFileSystem>(basePath / "Resources/gfx"));
		m_vfs.Mount("sfx", std::make_unique<DiskFileSystem>(basePath / "Resources/sfx"));
		m_vfs.Mount("model", std::make_unique<DiskFileSystem>(basePath / "Resources/models"));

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

		if (!renderer || !renderer->Initialise(render_config)) {
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error",
				"Could not initialise OpenGL.", nullptr);
			return;
		}

		while (!m_window.ShouldClose()) {
			m_window.PollEvents();
			m_timeManager.Update();

			renderer->BeginFrame(0.1f, 0.1f, 0.15f, 1.0f);
			m_sceneManager.Update(&m_timeManager);
			renderer->EndFrame();

			m_window.SwapBuffers();
		}
	}

	void Application::AddScene(std::unique_ptr<Scene> Scene)
	{
		m_sceneManager.AddScene(std::move(Scene));
	}
}