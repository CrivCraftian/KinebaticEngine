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

#include <Utilities/EntityInitialisers.h>

MainScene::MainScene()
{

}

MainScene::~MainScene()
{

}

void MainScene::AddSystems()
{
	KBT::Scene::AddSystems();

	m_sysManager.AddSystem(std::make_unique<RenderSystem>());

	m_sysManager.init(m_registry);
}

void MainScene::Init()
{
	auto& res = KBT::Core::Resources();
	auto& actions = Game()->Action();
	auto& physics = KBT::Core::Physics();

	KBT::ActionID Jump = actions.Declare("Jump");

	KBT::ActionID Move = actions.Declare("Move");
	KBT::ActionID Look = actions.Declare("Look");
	KBT::ActionID Rise = actions.Declare("Rise");

	Game()->Action().Bind(SDL_SCANCODE_SPACE, Jump, KBT::InputType::Held);

	actions.BindAxis(Look, KBT::MouseAxis::Move, { 0.002f, 0.002f });
	actions.BindAxis(Move, SDL_SCANCODE_W, {0.f, 1.f});
	actions.BindAxis(Move, SDL_SCANCODE_S, { 0.f, -1.f });
	actions.BindAxis(Move, SDL_SCANCODE_D, { 1.f, 0.f });
	actions.BindAxis(Move, SDL_SCANCODE_A, { -1.f, 0.f });

	actions.BindAxis(Rise, SDL_SCANCODE_SPACE, { 0.f, 1.f });
	actions.BindAxis(Rise, SDL_SCANCODE_LCTRL, { 0.f, -1.f });

	constexpr KBT::BehaviourID CameraMove = KBT::MakeBehaviour("CameraMove");
	constexpr KBT::BehaviourID CameraLook = KBT::MakeBehaviour("CameraLook");
	constexpr KBT::BehaviourID CameraRise = KBT::MakeBehaviour("CameraRise");


	Game()->Behaviour().Register(CameraMove, ABT::Behaviours::cameraMove);
	Game()->Behaviour().Register(CameraLook, ABT::Behaviours::cameraLook);
	Game()->Behaviour().Register(CameraRise, ABT::Behaviours::cameraRise);

	camera = KBT::ECS::CreateEntity(m_registry);
	sun = KBT::ECS::CreateEntity(m_registry);

	m_registry.emplace<KBT::DirectionalLight>(sun);

	m_registry.emplace<KBT::TransformComponent>(camera);
	m_registry.emplace<CameraComponent>(camera, 90.f, 1.f, 1000.f, true);
	m_registry.emplace<KBT::ActionListener>(camera, KBT::ActionListener{ { {Move, CameraMove}, { Look, CameraLook },{ Rise, CameraRise }, } });

	plane = ABT::CreateBox(m_registry, glm::vec3(10.f, 0.1f, 10.f), JPH::EMotionType::Static, KBT::Physics::Layers::STATIC);
	m_registry.emplace<MeshRenderer>(plane, &res.Request<KBT::Mesh>("model/Primitives/Plane.obj"), KBT::Material{ &res.Request<KBT::Shader>("shaders/basic"), &res.Request<KBT::Texture>("gfx/Megamind.jpg") });
	m_registry.get<KBT::TransformComponent>(plane).Scale = glm::vec3(10.f, 1.f, 10.f);

	cube = ABT::CreateBox(m_registry, glm::vec3(0.5f, 0.5f, 0.5f), JPH::EMotionType::Dynamic, KBT::Physics::Layers::MOVING);
	m_registry.emplace<MeshRenderer>(cube, &res.Request<KBT::Mesh>("model/Primitives/Cube.obj"), KBT::Material{ &res.Request<KBT::Shader>("shaders/basic"), &res.Request<KBT::Texture>("gfx/Megamind.jpg")});
	t = &m_registry.get<KBT::TransformComponent>(cube);

	physics.GetHandle(cube, m_registry)
		.SetWorldPosition(glm::vec3(0.f, 100.f, 0.f));
	
	Scene::Init();
}

void MainScene::Update(KBT::TimeManager* time)
{
	Scene::Update(time);
}

void MainScene::End()
{
	Scene::End();
}
