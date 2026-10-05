#pragma once

#include <Application.h>

extern KBT::Application* KBT::CreateApplication();

int main(int argc, char** argv) {
	auto app = KBT::CreateApplication();
	app->Run();
	delete app;
}