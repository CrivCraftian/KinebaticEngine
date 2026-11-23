#include <MainScene.h>
#include <ECS/ECS.h>

MainScene::MainScene()
{

}

MainScene::~MainScene()
{

}

void MainScene::Init()
{
	triangle = KBT::ECS::CreateEntity(m_registry);
}

void MainScene::Update(KBT::TimeManager* time)
{

}

void MainScene::End()
{

}
