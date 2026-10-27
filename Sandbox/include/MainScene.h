#pragma once

#include <Scene/Scene.h>

class MainScene : public KBT::Scene {
public:
	MainScene();
	~MainScene();

	void Init() override;
	void Update(KBT::TimeManager* time);
	void End() override;
	 
private:
	entt::entity triangle;
};