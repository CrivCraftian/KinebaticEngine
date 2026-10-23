#pragma once
#include <Core.h>

#include <Core/TimeManager.h>

#include <Scene/SystemManager.h>

#include <entt/entt.hpp>

namespace KBT {
        class Scene {
        public:
            Scene();
            virtual ~Scene();

            DISABLE_COPY_AND_MOVE(Scene);

            virtual void Init();
            virtual void Update(TimeManager* time);
            virtual void End();

        private:
            SystemManager m_sysManager;

            entt::registry m_registry;
        };
}