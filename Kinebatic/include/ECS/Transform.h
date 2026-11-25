#pragma once
#include <Core/KinebaticMath.h>
#include <glm/glm.hpp>

namespace KBT {
	struct TransformComponent {
	public:
		glm::vec3 Translation = { 0.f, 0.f, 0.f };
		glm::vec3 Rotation = { 0.f, 0.f, 0.f };
		glm::vec3 Scale = { 1.f, 1.f, 1.f };
	};
}