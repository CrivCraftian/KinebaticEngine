#pragma once
#include <Core/KinebaticMath.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace KBT {
	struct TransformComponent {
	public:
		glm::vec3 Translation = { 0.f, 0.f, 0.f };
		glm::quat Rotation = glm::quat(1.f, 0.f, 0.f, 0.f);
		glm::vec3 Scale = { 1.f, 1.f, 1.f };
	};
}