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
#include <Utilities/Generators.h>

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

	KBT::ActionID PushBall = actions.Declare("PushBall");

	KBT::ActionID Move = actions.Declare("Move");
	KBT::ActionID Look = actions.Declare("Look");
	KBT::ActionID Rise = actions.Declare("Rise");

	Game()->Action().Bind(KBT::MouseButton::Left, PushBall, KBT::InputType::Release);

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
	constexpr KBT::BehaviourID ballMove = KBT::MakeBehaviour("BallMove");


	Game()->Behaviour().Register(CameraMove, ABT::Behaviours::cameraMove);
	Game()->Behaviour().Register(CameraLook, ABT::Behaviours::cameraLook);
	Game()->Behaviour().Register(CameraRise, ABT::Behaviours::cameraRise);
	Game()->Behaviour().Register(ballMove, ABT::Behaviours::PushBall);

	camera = KBT::ECS::CreateEntity(m_registry);
	sun = KBT::ECS::CreateEntity(m_registry);

	auto colourMap = KBT::Material{ &res.Request<KBT::Shader>("shaders/basic"), &res.Request<KBT::Texture>("gfx/ColourMap.png") };

	m_registry.emplace<KBT::DirectionalLight>(sun);

	m_registry.emplace<KBT::TransformComponent>(camera);
	m_registry.emplace<CameraComponent>(camera, 90.f, 1.f, 1000.f, true);
	m_registry.emplace<KBT::ActionListener>(camera, KBT::ActionListener{ { {Move, CameraMove}, { Look, CameraLook },{ Rise, CameraRise }, } });

	//plane = ABT::CreateBox(m_registry, glm::vec3(10.f, 0.1f, 10.f), JPH::EMotionType::Static, KBT::Physics::Layers::STATIC);
	//m_registry.emplace<MeshRenderer>(plane, &res.Request<KBT::Mesh>("model/Primitives/Plane.obj"), KBT::Material{ &res.Request<KBT::Shader>("shaders/basic"), &res.Request<KBT::Texture>("gfx/Megamind.jpg") });
	//m_registry.get<KBT::TransformComponent>(plane).Scale = glm::vec3(10.f, 1.f, 10.f);

	//cube = ABT::CreateCapsule(m_registry, 0.3f, 0.2f, JPH::EMotionType::Dynamic, KBT::Physics::Layers::MOVING);
	//m_registry.emplace<MeshRenderer>(cube, &res.Request<KBT::Mesh>("model/Pin.obj"), colourMap);
	//t = &m_registry.get<KBT::TransformComponent>(cube);

	ABT::CreatePinSet(m_registry, glm::vec3(0.f, 0.5f, 7.f), glm::vec3(0.f, 0.f, 1.f), MeshRenderer(&res.Request<KBT::Mesh>("model/Pin.obj"), colourMap));

	aisle = ABT::CreateBox(m_registry, glm::vec3(1.f, 0.2f, 10.f), JPH::EMotionType::Static, KBT::Physics::Layers::STATIC);
	m_registry.emplace<MeshRenderer>(aisle, &res.Request<KBT::Mesh>("model/Aisle.obj"), colourMap);

	gutter = KBT::ECS::CreateEntity(m_registry);
	m_registry.emplace<KBT::TransformComponent>(gutter).Translation = glm::vec3(0.f, -0.1f, 0.f);
	m_registry.emplace<MeshRenderer>(gutter, &res.Request<KBT::Mesh>("model/Gutter.obj"), colourMap);

	fascade = KBT::ECS::CreateEntity(m_registry);
	m_registry.emplace<KBT::TransformComponent>(fascade).Translation = glm::vec3(0.f, 0.f, 0.f);
	m_registry.emplace<MeshRenderer>(fascade, &res.Request<KBT::Mesh>("model/Fascade.obj"), colourMap);

	ball = ABT::CreateSphere(m_registry, 0.25f, JPH::EMotionType::Dynamic, KBT::Physics::Layers::MOVING, 0.3f, 0.1f);
	m_registry.emplace<MeshRenderer>(ball, &res.Request<KBT::Mesh>("model/Ball.obj"), colourMap);
	m_registry.emplace<KBT::ActionListener>(ball, KBT::ActionListener{ { { PushBall, ballMove } } });

	//physics.GetHandle(cube, m_registry)
	//	.SetWorldPosition(glm::vec3(0.f, 0.6f, 0.f));
	//
	physics.GetHandle(ball, m_registry)
		.SetWorldPosition(glm::vec3(0.1f, 10.f, -5.f));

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
