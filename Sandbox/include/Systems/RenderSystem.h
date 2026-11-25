#pragma once

#include <Resources/Mesh.h>
#include <Resources/Shader.h>

#include <ECS/Systems/BaseSystem.h>

struct Material {
	KBT::Shader* shader = nullptr;
};

struct MeshRenderer {
	KBT::Mesh* mesh = nullptr;
	Material material;
};

class RenderSystem : public KBT::BaseSystem {
public:
	void init(entt::registry& reg) override;

	void Update(float deltaTime, entt::registry& reg) override;

	void end() override;
private:
};