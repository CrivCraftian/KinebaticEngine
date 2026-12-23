#pragma once
#include <Core.h>

#include <Core/TimeManager.h>

#include <Scene/SystemManager.h>
#include <Scene/GameEnvironment.h>

#include <entt/entt.hpp>

namespace KBT {
    class SceneManager;

    class Scene {
    public:
        Scene();
        virtual ~Scene();

        DISABLE_COPY_AND_MOVE(Scene);

        virtual void AddSystems();
        virtual void Init();
        virtual void Update(TimeManager* time);
        virtual void End();

    protected:
        GameEnvironment* Game() const { return m_Game; };
        SceneManager* SManager() const { return m_sceneManager; };

        SystemManager m_sysManager;

        entt::registry m_registry;

    private:
        friend SceneManager;
        void SetGameContext(GameEnvironment* gameContext) { m_Game = gameContext; m_sysManager.SetGameContext(gameContext); };

        void SetSceneManager(SceneManager* sceneManager) { m_sceneManager = sceneManager; };

        SceneManager* m_sceneManager = nullptr;

        GameEnvironment* m_Game = nullptr;
    };
}