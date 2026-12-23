#pragma once

#include <Scene/Scene.h>
#include <ECS/Transform.h>

class MainScene : public KBT::Scene {
public:
	MainScene();
	~MainScene();

	void AddSystems() override;
	void Init() override;
	void Update(KBT::TimeManager* time);
	void End() override;
	 
private:
	entt::entity cube, camera, sun;
	entt::entity plane;

	entt::entity example;

	entt::entity aisle, gutter, fascade, ball;

	KBT::TransformComponent* t;
};