#include <Systems/RenderSystem.h>
#include <ECS/Transform.h>
#include <ECS/Light.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <Core.h>
#include <Renderer/GraphicsContext.h>

void RenderSystem::init(entt::registry& reg)
{

}

void RenderSystem::Update(float deltaTime, entt::registry& reg)
{
	KBT::FrameData frameData;

	glm::mat4 viewProj(1.f);
	bool cameraPresent = false;

	// Scene cameras
	auto cameras = reg.view<KBT::TransformComponent, CameraComponent>();
	for (auto [entity, t, cam] : cameras.each()) {
		if (!cam.Primary) continue;

		glm::mat4 world = glm::translate(glm::mat4(1.f), t.Translation)
			* glm::mat4_cast(glm::quat(t.Rotation));

		glm::mat4 proj = glm::perspective(glm::radians(cam.FOV), KBT::Core::Graphics().GetAspect(), cam.Near, cam.Far);

		viewProj = proj * glm::inverse(world);
		cameraPresent = true;
	}

	if (!cameraPresent) return;

	frameData.viewProj = viewProj;
	
	for (auto [e, light] : reg.view<KBT::DirectionalLight>().each()) {
		frameData.lightDir = glm::normalize(light.direction);
		frameData.lightColour = light.colour * light.intensity;
		break;
	}

	KBT::Core::Graphics().SetFrame(frameData);

	// Mesh Renderer Components to Draw through graphics context
	auto view = reg.view<KBT::TransformComponent, MeshRenderer>();
	for (auto [entity, t, mr] : view.each()) {
		if (!mr.mesh || !mr.material.shader) continue;
		if (!mr.mesh->IsLoaded() || !mr.material.shader->IsLoaded()) continue;

		glm::mat4 model = glm::translate(glm::mat4(1.f), t.Translation)
			* glm::mat4_cast(glm::quat(t.Rotation))
			* glm::scale(glm::mat4(1.f), t.Scale);

		KBT::Core::Graphics().DrawMesh(*mr.mesh, mr.material, model);
	}
}

void RenderSystem::end(entt::registry& reg)
{

}
