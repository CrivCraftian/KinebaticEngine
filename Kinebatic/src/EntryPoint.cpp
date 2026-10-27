#include <Kinebatic.h>

extern KBT::Application* KBT::CreateApplication();

int main(int argc, char** argv) {
	auto app = KBT::CreateApplication();
	app->init();
	app->Run();
	delete app;
}