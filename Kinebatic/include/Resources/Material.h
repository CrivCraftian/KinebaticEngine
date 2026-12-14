#pragma once

#include <glm/glm.hpp>
#include <Resources/Shader.h>
#include <Resources/Texture.h>

namespace KBT {
	struct Material {
		KBT::Shader* shader = nullptr;
		KBT::Texture* albedo = nullptr;
		glm::vec3 tint{ 1.f };
	};
}