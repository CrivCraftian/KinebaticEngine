#pragma once

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Collision/ObjectLayer.h>
#include <Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h>

JPH_SUPPRESS_WARNINGS

// Jolt layers setup
// Required for basic physics to function
// Additional unused layers are for further development

namespace KBT::Physics {
	namespace Layers {
		static constexpr JPH::ObjectLayer STATIC = 0;
		static constexpr JPH::ObjectLayer MOVING = 1;
		static constexpr JPH::ObjectLayer PROJECTILE = 2;
		static constexpr JPH::ObjectLayer PLAYER = 3;
		static constexpr JPH::ObjectLayer NUM_LAYERS = 4;
	}

	class ObjectLayerPairFilterImpl : public JPH::ObjectLayerPairFilter {
	public:
		virtual bool ShouldCollide(JPH::ObjectLayer obj1, JPH::ObjectLayer obj2) const override {
			switch (obj1) {
			case Layers::STATIC:
				return obj2 == Layers::MOVING;
				break;
			case Layers::MOVING:
				return true;
			case Layers::PROJECTILE:
				return obj2 == Layers::STATIC || obj2 == Layers::MOVING;
			case Layers::PLAYER:
				return obj2 == Layers::STATIC || obj2 == Layers::MOVING;
			default:
				JPH_ASSERT(false);
				return false;
			}
		}
	};

	namespace BroadPhaseLayers {
		static constexpr JPH::BroadPhaseLayer STATIC(0);
		static constexpr JPH::BroadPhaseLayer MOVING(1);
		static constexpr JPH::BroadPhaseLayer PROJECTILE(2);
		static constexpr JPH::BroadPhaseLayer PLAYER(3);
		static constexpr JPH::uint NUM_LAYERS(4);
	}

	class BPlayerInterfaceImpl final : public JPH::BroadPhaseLayerInterface {
	public:
		BPlayerInterfaceImpl() {
			mObjectsToBroadPhase[Layers::STATIC] = BroadPhaseLayers::STATIC;
			mObjectsToBroadPhase[Layers::MOVING] = BroadPhaseLayers::MOVING;
			mObjectsToBroadPhase[Layers::PROJECTILE] = BroadPhaseLayers::PROJECTILE;
			mObjectsToBroadPhase[Layers::PLAYER] = BroadPhaseLayers::PLAYER;
		}

		virtual JPH::uint GetNumBroadPhaseLayers() const override {
			return BroadPhaseLayers::NUM_LAYERS;
		}

		virtual JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer inLayer) const override {
			JPH_ASSERT(inLayer < Layers::NUM_LAYERS);
			return mObjectsToBroadPhase[inLayer];
		}

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
		virtual const char* GetBroadPhaseLayerName(JPH::BroadPhaseLayer inLayer) const override {
			switch ((JPH::BroadPhaseLayer::Type)inLayer) {
				case (JPH::BroadPhaseLayer::Type)BroadPhaseLayers::STATIC; return "STATIC";
					case (JPH::BroadPhaseLayer::Type)BroadPhaseLayers::MOVING; return "MOVING";
					default: JPH_ASSERT(false); return "INVALID";
			}
		}
#endif

	private:
		JPH::BroadPhaseLayer mObjectsToBroadPhase[Layers::NUM_LAYERS];
	};

	class ObjectVsBroadPhaseLayerFilterImpl : public JPH::ObjectVsBroadPhaseLayerFilter {
	public:
		virtual bool ShouldCollide(JPH::ObjectLayer inLayer1, JPH::BroadPhaseLayer inLayer2) const override {
			switch (inLayer1) {
			case Layers::STATIC:
				return inLayer2 == BroadPhaseLayers::MOVING;
			case Layers::MOVING:
				return true;
			case Layers::PROJECTILE:
				return inLayer2 == BroadPhaseLayers::STATIC || inLayer2 == BroadPhaseLayers::MOVING;
			case Layers::PLAYER:
				return inLayer2 == BroadPhaseLayers::STATIC || inLayer2 == BroadPhaseLayers::MOVING;
			default:
				JPH_ASSERT(false);
				return false;
			}
		}
	};
}