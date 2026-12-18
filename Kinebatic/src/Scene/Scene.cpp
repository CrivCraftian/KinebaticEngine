#include <Scene/Scene.h>
#include <ECS/Systems/ActionSystem.h>

namespace KBT {
    Scene::Scene() : m_sysManager(Game())
    {

    }

    Scene::~Scene()
    {
    }

    void Scene::Init()
    {
        m_sysManager.AddSystem(std::make_unique<ActionSystem>());
        m_sysManager.init(m_registry);
    }

    void Scene::Update(TimeManager* time)
    {
        m_sysManager.Update(time, m_registry);
    }

    void Scene::End()
    {
        m_sysManager.End(m_registry);
    } 
}