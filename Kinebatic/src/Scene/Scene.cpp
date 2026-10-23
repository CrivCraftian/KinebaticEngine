#include <Scene/Scene.h>

namespace KBT {
    Scene::Scene()
    {
    }

    Scene::~Scene()
    {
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
    } 
}