#pragma once

// Application settings header
namespace KBT {
	struct WindowSettings {
		int width = 1920;
		int height = 1080;
		bool fullscreen = false;
		bool vsync = true;
		bool mouseLocked = false;
	};

	struct InputSettings {
		float mouseSensitivity = 1.f;
		bool invertY = false;
	};

	struct ApplicationSettings {
		WindowSettings window;
		InputSettings input;
	};
}