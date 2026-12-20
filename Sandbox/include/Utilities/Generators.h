#pragma once

#include <Core.h>
#include <Physics/PhysicsEngine.h>

#include <entt/entt.hpp>

#include <vector>
#include <glm/glm.hpp>

#include <Systems/RenderSystem.h>

#include <Utilities/EntityInitialisers.h>

namespace ABT {
	inline std::vector<entt::entity> CreatePinSet(entt::registry& registry, const glm::vec3& initialPin, const glm::vec3& direction, const MeshRenderer& meshRenderer) {
		std::vector<entt::entity> pins;

		constexpr float spacing = 0.4f;

		glm::vec3 forward = glm::normalize(direction);
		glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.f, 1.f, 0.f)));

		for (int row = 0; row < 4; ++row) {
			for (int col = 0; col <= row; ++col) {
				glm::vec3 position =
					initialPin
					+ forward * (spacing * row)
					+ right * (spacing * (col - row * 0.5f));

				entt::entity pin = CreateCylinder(registry, 0.05f, 0.4f, JPH::EMotionType::Dynamic, KBT::Physics::Layers::MOVING, 0.3f, 0.15f);
				registry.emplace<MeshRenderer>(pin, meshRenderer);
				KBT::Core().Physics().GetHandle(pin, registry).SetWorldPosition(position);

				pins.push_back(pin);
			}

		}

		return pins;
	}
}