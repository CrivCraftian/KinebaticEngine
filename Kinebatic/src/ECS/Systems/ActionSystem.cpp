#include "ECS/Systems/ActionSystem.h"
#include <ECS/ActionListener.h>

namespace KBT {
	void ActionSystem::Update(float deltaTime, entt::registry& reg)
	{
		m_actionTemp.clear();
		for (auto e : reg.view<ActionListener>()) {
			m_actionTemp.push_back(e);
		}
		if (m_actionTemp.empty()) return;

		GameContext()->Action().Consume([&](const ConsumedAction& a) {
			for (auto e : m_actionTemp) {
				if (!reg.valid(e)) continue;

				auto* al = reg.try_get<ActionListener>(e);
				if (!al) continue;
				for (auto& entry : al->entries) {
					if (entry.action != a.action) continue;

					BehaviourHandler h = GameContext()->Behaviour().Find(entry.behaviour);
					BehaviourContext ctx{ e, a, reg, *GameContext() };
					if (h && h(ctx)) return true;
				}
			}
			return false;
			});
	}
}