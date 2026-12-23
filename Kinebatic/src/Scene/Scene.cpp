#include <Scene/Scene.h>
#include <ECS/Systems/ActionSystem.h>
#include <Physics/PhysicsSystem.h>

namespace KBT {
    Scene::Scene() : m_sysManager(Game())
    {

    }

    Scene::~Scene()
    {
    }

    void Scene::AddSystems()
    {
        m_sysManager.AddSystem(std::make_unique<KBT::Physics::PhysicsSystem>());
        m_sysManager.AddSystem(std::make_unique<ActionSystem>());
    }

    void Scene::Init()
    {

    }

    void Scene::Update(TimeManager* time)
    {
        m_sysManager.Update(time, m_registry);
    }

    void Scene::End()
    {
        m_sysManager.End(m_registry);
        m_registry.clear();
    } 
}