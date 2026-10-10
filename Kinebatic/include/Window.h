#pragma once

#include <Windows.h>
#include <string>

namespace KBT {
	using MessageHandler = LRESULT(CALLBACK*)(void*, HWND, UINT, WPARAM, LPARAM);

	class Window {
	public:
		Window(const std::string& title, MessageHandler handler, void* context, int width, int height, bool fullscreen);
		~Window();

		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;

		void Close();

		HWND GetHandle() { return m_handle; };

	private:
		static LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

		HWND m_handle = nullptr;
		HINSTANCE instance;
		LPCSTR applicationName = "KinebaticEngineWindow";
		MessageHandler m_MessageHandler = nullptr;
		void* m_MessageContext = nullptr;
		bool fullscreen = false;
	};
}