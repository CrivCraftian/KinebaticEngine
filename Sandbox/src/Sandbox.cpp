#include <Kinebatic.h>

class Sandbox : public KBT::Application {
public:
	Sandbox() {

	}

	~Sandbox() {

	}
};

KBT::Application* KBT::CreateApplication()
{
	return new Sandbox();
}