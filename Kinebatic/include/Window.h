#pragma once

#include <Macros.h>

#include <sdl3/SDL.h>
#include <string>
#include <functional>

namespace KBT {
	class Window {
	public: 
		Window(const std::string& title, int width, int height, bool fullscreen);
		~Window();

		DISABLE_COPY_AND_MOVE(Window);

		// Polls window event's through SDL
		void PollEvents(const std::function<void(const SDL_Event&)>& onEvent);
		void SwapBuffers() { SDL_GL_SwapWindow(m_window); };
		bool ShouldClose() const { return m_shouldClose; };

		void SetMouseCaptured(bool wanted) { m_captureWanted = wanted; ApplyCapture(); };
		bool MouseCaptured() const { return m_captureWanted; };

	private:
		SDL_Window* m_window = nullptr;
		SDL_GLContext m_context = nullptr;
		bool m_shouldClose = false;

		bool m_captureWanted = false;
		bool m_focused = true;
		void ApplyCapture();
	};
}