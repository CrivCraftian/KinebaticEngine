#include <Window.h>
#include <stdexcept>

#include <imgui.h>

KBT::Window::Window(const std::string& title, MessageHandler handler, void* context, int width, int height, bool fullscreen)
{
	DEVMODE dmScreenSettings;
	this->fullscreen = fullscreen;

	instance = GetModuleHandle(NULL);
	int posX, posY;

	m_MessageHandler = handler;
	m_MessageContext = context;

	WNDCLASSEX windowClass{};
	windowClass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	windowClass.lpfnWndProc = WndProc;
	windowClass.cbClsExtra = 0;
	windowClass.cbWndExtra = 0;
	windowClass.hInstance = instance;
	windowClass.hIcon = LoadIcon(NULL, IDI_WINLOGO);
	windowClass.hIconSm = windowClass.hIcon;
	windowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	windowClass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	windowClass.lpszMenuName = NULL;
	windowClass.lpszClassName = applicationName;
	windowClass.cbSize = sizeof(WNDCLASSEXW);

	RegisterClassEx(&windowClass);

	if (this->fullscreen) {
		width = GetSystemMetrics(SM_CXSCREEN);
		height = GetSystemMetrics(SM_CYSCREEN);

		memset(&dmScreenSettings, 0, sizeof(dmScreenSettings));
		dmScreenSettings.dmSize = sizeof(dmScreenSettings);
		dmScreenSettings.dmPelsWidth = (unsigned long)width;
		dmScreenSettings.dmPelsHeight = (unsigned long)height;
		dmScreenSettings.dmBitsPerPel = 32;
		dmScreenSettings.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;

		ChangeDisplaySettings(&dmScreenSettings, CDS_FULLSCREEN);

		posX = posY = 0;
	}
	else {
		posX = (GetSystemMetrics(SM_CXSCREEN) - width) / 2;
		posY = (GetSystemMetrics(SM_CYSCREEN) - height) / 2;
	}

	m_handle = CreateWindowEx(WS_EX_APPWINDOW, applicationName, title.c_str(),
		WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME, posX, posY, width, height, NULL, NULL, instance, this);

	if (m_handle == nullptr)
	{
		MessageBox(nullptr, "CreateWindowEx failed", "Error", MB_OK);
		return;
	}


	ShowWindow(m_handle, SW_SHOW);

	SetForegroundWindow(m_handle);
	SetFocus(m_handle);

	return;
}

KBT::Window::~Window()
{
	Close();
}

void KBT::Window::Close()
{
	ShowCursor(true);

	if (fullscreen) {
		ChangeDisplaySettings(NULL, 0);
	}

	DestroyWindow(m_handle);
	m_handle = NULL;

	UnregisterClass(applicationName, instance);
	instance = NULL;

	return;
}

//extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK KBT::Window::WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	Window* window = nullptr;

	if (message == WM_NCCREATE)
	{
		const auto* createStruct =
			reinterpret_cast<CREATESTRUCT*>(lParam);

		window = static_cast<Window*>(createStruct->lpCreateParams);

		SetWindowLongPtr(
			hwnd,
			GWLP_USERDATA,
			reinterpret_cast<LONG_PTR>(window));
	}
	else
	{
		window = reinterpret_cast<Window*>(
			GetWindowLongPtr(hwnd, GWLP_USERDATA));
	}

	switch (message) {
	case WM_DESTROY:
	{
		PostQuitMessage(0);
		return 0;
	}
	case WM_CLOSE: {
		DestroyWindow(hwnd);
		return 0;
	}
	}

	if (window && window->m_MessageHandler)
	{
		return window->m_MessageHandler(
			window->m_MessageContext,
			hwnd, message, wParam, lParam);
	}

	//if (ImGui_ImplWin32_WndProcHandler(hwnd, message, wParam, lParam))
	//	return true;

	return DefWindowProc(hwnd, message, wParam, lParam);
}
