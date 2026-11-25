#include <Systems/RenderSystem.h>
#include <ECS/Transform.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <Core.h>
#include <Renderer/GraphicsContext.h>

void RenderSystem::init(entt::registry& reg)
{
}

void RenderSystem::Update(float deltaTime, entt::registry& reg)
{
	glm::mat4 proj = glm::perspective(glm::radians(60.f), 16.f / 9.f, 0.1f, 100.f);
	glm::mat4 cam = glm::translate(glm::mat4(1.f), glm::vec3(0, 0, -4));
	glm::mat4 viewProj = proj * cam;

	auto view = reg.view<KBT::TransformComponent, MeshRenderer>();
	for (auto [entity, t, mr] : view.each()) {
		if (!mr.mesh || !mr.material.shader) continue;
		if (!mr.mesh->IsLoaded() || !mr.material.shader->IsLoaded()) continue;

		glm::mat4 model = glm::translate(glm::mat4(1.f), t.Translation)
			* glm::mat4_cast(glm::quat(t.Rotation))
			* glm::scale(glm::mat4(1.f), t.Scale);

		KBT::Core::Graphics().Draw(*mr.mesh, *mr.material.shader, viewProj * model);
	}
}

void RenderSystem::end()
{
}
