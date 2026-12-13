#include <Scene/GameEnvironment.h>
#include <Core/Input.h>
#include <Core.h>

namespace KBT {
	void GameEnvironment::Update(TimeManager* time)
	{
		m_actionMap.Update(Core::Input(), time->DeltaTime());
	}
}