#include <MainScene.h>
#include <ECS/ECS.h>

#include <ECS/Transform.h>
#include <Systems/RenderSystem.h>

#include <Core.h>
#include <Kinebatic.h>

#include <ActionBehaviours.h>
#include <ECS/ActionListener.h>
#include <ECS/Light.h>

#include <Resources/Material.h>

MainScene::MainScene()
{
	m_sysManager.AddSystem(std::make_unique<RenderSystem>());
}

MainScene::~MainScene()
{

}

void MainScene::Init()
{
	auto& res = KBT::Core::Resources();
	auto& actions = Game()->Action();

	KBT::ActionID Jump = actions.Declare("Jump");
	KBT::ActionID Look = actions.Declare("Look");

	Game()->Action().Bind(SDL_SCANCODE_SPACE, Jump, KBT::InputType::Held);
	actions.BindAxis(Look, KBT::MouseAxis::Move, { 0.002f, 0.002f });

	constexpr KBT::BehaviourID PlayerJump = KBT::MakeBehaviour("PlayerJump");
	constexpr KBT::BehaviourID CameraLook = KBT::MakeBehaviour("CameraLook");

	Game()->Behaviour().Register(PlayerJump, ABT::Behaviours::playerJump);
	Game()->Behaviour().Register(CameraLook, ABT::Behaviours::cameraLook);

	triangle = KBT::ECS::CreateEntity(m_registry);
	camera = KBT::ECS::CreateEntity(m_registry);
	sun = KBT::ECS::CreateEntity(m_registry);

	m_registry.emplace<KBT::DirectionalLight>(sun);

	t = &m_registry.emplace<KBT::TransformComponent>(camera);
	m_registry.emplace<CameraComponent>(camera, 90.f, 1.f, 1000.f, true);
	m_registry.emplace<KBT::ActionListener>(camera, KBT::ActionListener{ { { Look, CameraLook } } });

	m_registry.emplace<KBT::TransformComponent>(triangle);
	m_registry.emplace<MeshRenderer>(triangle, &res.Request<KBT::Mesh>("model/Cube.obj"), KBT::Material{ &res.Request<KBT::Shader>("shaders/basic"), &res.Request<KBT::Texture>("gfx/Megamind.jpg")});
	m_registry.emplace<KBT::ActionListener>(triangle, KBT::ActionListener{ { { Jump, PlayerJump } } });
	
	Scene::Init();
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
	Scene::End();
}
