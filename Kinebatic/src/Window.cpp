#include <Window.h>
#include <KBTpch.h>

namespace KBT {
	Window::Window(const std::string& title, int width, int height, bool fullscreen)
	{
		if (!SDL_Init(SDL_INIT_VIDEO)) {
			throw std::runtime_error(SDL_GetError());
		}

		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
		SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
		SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

		SDL_WindowFlags flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;
		if (fullscreen) flags |= SDL_WINDOW_FULLSCREEN;

		m_window = SDL_CreateWindow(title.c_str(), width, height, flags);
		if (!m_window) throw std::runtime_error(SDL_GetError());

		m_context = SDL_GL_CreateContext(m_window);
		if (!m_context) throw std::runtime_error(SDL_GetError());

		SDL_GL_SetSwapInterval(1);
	}

	Window::~Window() {
		if (m_context) SDL_GL_DestroyContext(m_context);
		if (m_window) SDL_DestroyWindow(m_window);
		SDL_Quit();
	}

	void Window::PollEvents(const std::function<void(const SDL_Event&)>& onEvent) {
		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_EVENT_QUIT) m_shouldClose = true;

			if (e.type == SDL_EVENT_WINDOW_FOCUS_LOST) { m_focused = false; ApplyCapture(); }
			if (e.type == SDL_EVENT_WINDOW_FOCUS_GAINED) { m_focused = true;  ApplyCapture(); }

			onEvent(e);
		}
	}

	void Window::ApplyCapture()
	{
		SDL_SetWindowRelativeMouseMode(m_window, m_captureWanted && m_focused);
	}
}