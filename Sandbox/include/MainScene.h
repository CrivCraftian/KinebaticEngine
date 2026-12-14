#pragma once

#include <Scene/Scene.h>
#include <ECS/Transform.h>

class MainScene : public KBT::Scene {
public:
	MainScene();
	~MainScene();

	void Init() override;
	void Update(KBT::TimeManager* time);
	void End() override;
	 
private:
	entt::entity triangle, camera, sun;

	KBT::TransformComponent* t;
};