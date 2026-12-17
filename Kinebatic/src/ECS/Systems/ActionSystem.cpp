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

		auto& game = *GameContext();

		game.Action().Consume([&](const ConsumedAction& a) {
			for (auto e : m_actionTemp) {
				if (!reg.valid(e)) continue;
				auto* al = reg.try_get<ActionListener>(e);
				if (!al) continue;
				for (auto& entry : al->entries) {
					if (entry.action != a.action) continue;
					BehaviourHandler h = game.Behaviour().Find(entry.behaviour);
					if (!h) continue;
					BehaviourContext ctx{ e, a, reg, game };
					if (h(ctx)) return true;
				}
			}
			return false;
			});

		for (auto e : m_actionTemp) {
			if (!reg.valid(e)) continue;
			auto* al = reg.try_get<ActionListener>(e);
			if (!al) continue;
			for (auto& entry : al->entries) {
				if (!game.Action().IsAxis(entry.action)) continue;
				BehaviourAxisHandler h = game.Behaviour().FindAxis(entry.behaviour);
				if (!h) continue;
				BehaviourAxisContext ctx{ e, game.Action().Value(entry.action), deltaTime, reg, game };
				h(ctx);
			}
		}
	}
}