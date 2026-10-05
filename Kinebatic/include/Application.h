#pragma once

namespace KBT {
	class Application {
	public:
		Application();
		~Application();

		void Run();
	};

	Application* CreateApplication();
}