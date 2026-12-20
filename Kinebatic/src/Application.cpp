#include <Application.h>
#include <Window.h>
#include <Renderer/RendererFactory.h>

#include <Filesystem/DiskFileSystem.h>

#include <Resources/Texture.h>

#include <Core.h>

namespace KBT {
	Application::Application() : m_window("Kinebatic Engine", m_settings.window.width, m_settings.window.height, false),
		m_resourceManager(m_vfs),
		m_timeManager(), 
		m_sceneManager(),
		m_physics()
	{
		m_resourceManager.ToggleDebug();

		basePath = SDL_GetBasePath();

		// Mounts folders in Resources
		m_vfs.Mount("gfx", std::make_unique<DiskFileSystem>(basePath / "Resources/gfx"));
		m_vfs.Mount("sfx", std::make_unique<DiskFileSystem>(basePath / "Resources/sfx"));
		m_vfs.Mount("model", std::make_unique<DiskFileSystem>(basePath / "Resources/models"));
		m_vfs.Mount("shaders", std::make_unique<DiskFileSystem>(basePath / "Resources/shaders"));

		m_renderer = RendererFactory::Create(m_window);

		m_physics.Init();

		// Set's core globals
		Core::s_resources = &m_resourceManager;
		Core::s_time = &m_timeManager;
		Core::s_scenes = &m_sceneManager;
		Core::s_input = &m_inputManager;
		Core::s_graphics = m_renderer.get();
		Core::s_physics = &m_physics;

		// Registers data types
		// Will likely move this
		m_resourceManager.RegisterType<Mesh>({ ".obj" });
		m_resourceManager.RegisterType<Shader>({ ".vert", ".frag"}, true);
		m_resourceManager.RegisterType<Texture>({ ".png", ".jpg", ".jpeg", ".tga" });

		// Scans resources to initialisation
		m_resourceManager.ScanMounts();
	}

	Application::~Application() {
		Core::s_resources = nullptr;
		Core::s_time = nullptr;
		Core::s_scenes = nullptr;
		Core::s_input = nullptr;
		Core::s_graphics = nullptr;
		Core::s_physics = nullptr;
	}

	void Application::init()
	{
		m_sceneManager.LoadScene(0);
	}

	void Application::Run() {
		MSG message{};

		// Render Configuration
		RendererConfig render_config{
			m_settings.window.width,
			m_settings.window.height,
			m_settings.window.vsync,
			m_settings.window.fullscreen,
			200.f,
			0.1f
		};

		if (!m_renderer || !m_renderer->Initialise(render_config)) {
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error",
				"Could not initialise OpenGL.", nullptr);
			return;
		}

		while (!m_window.ShouldClose()) {
			m_inputManager.BeginFrame();
			m_window.PollEvents([this](const SDL_Event& e) {
				m_inputManager.ProcessEvent(e);
				});
			m_inputManager.Update();
			m_timeManager.Update();
			m_resourceManager.Update();

			m_renderer->BeginFrame(0.1f, 0.1f, 0.15f, 1.0f);
			m_sceneManager.Update(&m_timeManager);
			m_renderer->EndFrame();

			m_window.SwapBuffers();
			m_inputManager.EndFrame();
		}
	}

	void Application::AddScene(std::unique_ptr<Scene> Scene)
	{
		m_sceneManager.AddScene(std::move(Scene));
	}
}