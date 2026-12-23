#include <Physics/PhysicsEngine.h>

static void TraceImpl(const char* inFMT, ...) {
	va_list list;
	va_start(list, inFMT);
	char buffer[1024];
	vsnprintf(buffer, sizeof(buffer), inFMT, list);
	va_end(list);

	KBT_INFO(buffer);
}

#ifdef JPH_ENABLE_ASSERTS
	
static bool AssertFailedImpl(const char* inExpression, const char* inMessage, const char* inFile, JPH::uint inLine) {
	std::cout << inFile << ":" << inLine << ": (" << inExpression << ") " << (inMessage != nullptr ? inMessage : "") << std::endl;

	return true;
}

#endif

namespace KBT::Physics {
	void PhysicsEngine::Init()
	{
		static bool joltInit = false;
		if (!joltInit) {
			JPH::RegisterDefaultAllocator();
			JPH::Factory::sInstance = new JPH::Factory();
			JPH::RegisterTypes();
			joltInit = true;
		}

		m_shutdown = false;

		m_TempAllocator = new JPH::TempAllocatorImpl(32 * 1024 * 1024);
		m_JobSystem = new JPH::JobSystemThreadPool(
			JPH::cMaxPhysicsJobs,
			JPH::cMaxPhysicsBarriers,
			std::thread::hardware_concurrency() - 1
		);

		m_PhysicsSystem = new JPH::PhysicsSystem();
		m_PhysicsSystem->Init(
			cMaxBodies,
			cMaxBodyMutexes,
			cMaxBodyPairs,
			cMaxContactConstraints,
			broadPhaseLayerInterface,
			objectVsBroadPhaseLayerFilter,
			objectLayerPairFilter
		);

		m_PhysicsSystem->SetContactListener(&m_ContactListener);
		m_PhysicsSystem->SetBodyActivationListener(&m_BodyActivationListener);
	}

	void PhysicsEngine::Update(TimeManager* time)
	{
		constexpr int cCollisionStep = 1;
		m_PhysicsSystem->Update(time->DeltaTime(), cCollisionStep, m_TempAllocator, m_JobSystem);
	}

	void PhysicsEngine::Shutdown()
	{
		m_shutdown = true;

		delete m_PhysicsSystem;
		m_PhysicsSystem = nullptr;

		delete m_TempAllocator;
		m_TempAllocator = nullptr;
		
		delete m_JobSystem;
		m_JobSystem = nullptr;


		static bool joltShutdown = false;
		if (!joltShutdown) {
			JPH::UnregisterTypes();
			delete JPH::Factory::sInstance;
			JPH::Factory::sInstance = nullptr;
			joltShutdown = true;
		}
	}

	PhysicsHandle PhysicsEngine::GetHandle(entt::entity entity, entt::registry& reg)
	{
		return PhysicsHandle(entity, reg, m_PhysicsSystem->GetBodyInterface(), this);
	}

	void PhysicsEngine::Clear()
	{
		if (!m_PhysicsSystem) return;

		JPH::BodyInterface& bodies = m_PhysicsSystem->GetBodyInterface();

		JPH::BodyIDVector ids;
		m_PhysicsSystem->GetBodies(ids);

		for (const JPH::BodyID& id : ids) {
			if (bodies.IsAdded(id)) bodies.RemoveBody(id);
			bodies.DestroyBody(id);
		}
	}
}