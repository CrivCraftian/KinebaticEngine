#include <Kinebatic.h>
#include <MainScene.h>

class Sandbox : public KBT::Application {
public:
	Sandbox() {
		AddScene(std::make_unique<MainScene>());
	}
};

KBT::Application* KBT::CreateApplication()
{
	return new Sandbox();
}