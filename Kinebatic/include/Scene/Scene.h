#pragma once
#include <Core.h>

#include <Core/TimeManager.h>

#include <Scene/SystemManager.h>
#include <Scene/GameEnvironment.h>

#include <entt/entt.hpp>

namespace KBT {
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

            SystemManager m_sysManager;

            entt::registry m_registry;

        private:
            friend SceneManager;
            void SetGameContext(GameEnvironment* gameContext) { m_Game = gameContext; m_sysManager.SetGameContext(gameContext); };

            GameEnvironment* m_Game;
        };
}