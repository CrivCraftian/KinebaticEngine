#include <Application.h>
#include <Window.h>
#include <Renderer/RendererFactory.h>

#include <Filesystem/DiskFileSystem.h>

#include <Resources/Texture.h>

#include <Core.h>

namespace KBT {
	Application::Application() :
		m_window("Kinebatic Engine", m_settings.window.width, m_settings.window.height, false),
		m_resourceManager(m_vfs),
		m_timeManager(),
		m_sceneManager(),
		m_physics(),
		m_inputManager(&m_window)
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

		// Set's core static globals
		Core::s_resources = &m_resourceManager;
		Core::s_time = &m_timeManager;
		Core::s_scenes = &m_sceneManager;
		Core::s_input = &m_inputManager;
		Core::s_graphics = m_renderer.get();
		Core::s_physics = &m_physics;

		// Registers data types
		m_resourceManager.RegisterType<Mesh>({ ".obj" });
		m_resourceManager.RegisterType<Shader>({ ".vert", ".frag"}, true);
		m_resourceManager.RegisterType<Texture>({ ".png", ".jpg", ".jpeg", ".tga" });

		// Scans resources to initialisation
		m_resourceManager.ScanMounts();
	}

	Application::~Application() {
		m_sceneManager.Shutdown();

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

		// Initialises renderer
		if (!m_renderer || !m_renderer->Initialise(render_config)) {
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error",
				"Could not initialise OpenGL.", nullptr);
			return;
		}

		// Locks mouse to window
		m_inputManager.SetMouseLocked(true);

		while (!m_window.ShouldClose()) {
			m_inputManager.BeginFrame();
			m_window.PollEvents([this](const SDL_Event& e) {
				switch (e.type) {
				case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
					OnResize(e.window.data1, e.window.data2);
					break;

				case SDL_EVENT_KEY_DOWN:
					if (e.key.scancode == SDL_SCANCODE_ESCAPE && !e.key.repeat) {
						m_inputManager.SetMouseLocked(!m_inputManager.MouseLocked());
					}
					break;

				default:
					break;
				}

				m_inputManager.ProcessEvent(e);
				});

			// Update order is important here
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

	void Application::OnResize(int w, int h)
	{
		// Resizes viewport
		if (w <= 0 || h <= 0) return;
		m_renderer->SetViewport(w, h);

		m_settings.window.width = w;
		m_settings.window.height = h;
	}

	void Application::AddScene(std::unique_ptr<Scene> Scene)
	{
		m_sceneManager.AddScene(std::move(Scene));
	}
}