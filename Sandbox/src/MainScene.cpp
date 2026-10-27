#include <MainScene.h>
#include <ECS/ECS.h>
#include <Renderer/Mesh.h>

MainScene::MainScene()
{

}

MainScene::~MainScene()
{

}

void MainScene::Init()
{
	triangle = KBT::ECS::CreateEntity(m_registry);
	m_registry.emplace<KBT::TriangleMesh>(triangle);
}

void MainScene::Update(KBT::TimeManager* time)
{

}

void MainScene::End()
{

}
