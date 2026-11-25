#include <MainScene.h>
#include <ECS/ECS.h>

#include <ECS/Transform.h>
#include <Systems/RenderSystem.h>

#include <Core.h>
#include <Kinebatic.h>

MainScene::MainScene()
{
	m_sysManager.AddSystem(std::make_unique<RenderSystem>());
}

MainScene::~MainScene()
{

}

void MainScene::Init()
{
	triangle = KBT::ECS::CreateEntity(m_registry);
	camera = KBT::ECS::CreateEntity(m_registry);

	t = &m_registry.emplace<KBT::TransformComponent>(camera);
	m_registry.emplace<CameraComponent>(camera, 90.f, 1.f, 1000.f, true);

	m_registry.emplace<KBT::TransformComponent>(triangle);
	m_registry.emplace<MeshRenderer>(triangle, &KBT::Core::Resources().Request<KBT::Mesh>("model/teapot.obj"), Material{&KBT::Core::Resources().Request<KBT::Shader>("shaders/basic")});
}

void MainScene::Update(KBT::TimeManager* time)
{
	Scene::Update(time);
	if (t) {
		t->Translation.z += 0.01f;
	}

}

void MainScene::End()
{

}
