#pragma once

#include <Resources/Mesh.h>
#include <Resources/Shader.h>
#include <Resources/Texture.h>
#include <Resources/Material.h>

#include <ECS/Systems/BaseSystem.h>

struct MeshRenderer {
	KBT::Mesh* mesh = nullptr;
	KBT::Material material;
};

struct CameraComponent {
	float FOV = 60.f;
	float Near = 0.1f;
	float Far = 1000.f;
	bool Primary = true;
};

class RenderSystem : public KBT::BaseSystem {
public:
	void init(entt::registry& reg) override;

	void Update(float deltaTime, entt::registry& reg) override;

	void end(entt::registry& reg) override;
private:
};