#include <Renderer/Renderer.h>
#include <ECS/Transform.h>
#include <Renderer/Mesh.h>

namespace KBT {
	Renderer::Renderer()
	{

	}

	Renderer::~Renderer()
	{

	}

	void Renderer::init()
	{

	}

	void Renderer::Update(entt::registry& reg)
	{
		for (auto& e : reg.view<TransformComponent, Mesh>()) {

		}
	}
}