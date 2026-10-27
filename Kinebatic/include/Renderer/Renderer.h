#pragma once
#include <entt/entt.hpp>

namespace KBT {
	class Renderer {
	public:
		Renderer();
		~Renderer();

		void init();
		void Update(entt::registry& reg);
	};
}