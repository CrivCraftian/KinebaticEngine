#pragma once

#include <Macros.h>

#include <sdl3/SDL.h>
#include <string>

namespace KBT {
	class Window {
	public: 
		Window(const std::string& title, int width, int height, bool fullscreen);
		~Window();

		DISABLE_COPY_AND_MOVE(Window);

		void PollEvents();
		void SwapBuffers() { SDL_GL_SwapWindow(m_window); };
		bool ShouldClose() const { return m_shouldClose; };

	private:
		SDL_Window* m_window = nullptr;
		SDL_GLContext m_context = nullptr;
		bool m_shouldClose = false;
	};
}