#pragma once

#include <glm/glm.hpp>

namespace KBT {
	struct DirectionalLight {
		glm::vec3 direction{ -0.4f, -1.f, -0.3f };
		glm::vec3 colour{ 1.f };
		float intensity = 1.f;
	};
}