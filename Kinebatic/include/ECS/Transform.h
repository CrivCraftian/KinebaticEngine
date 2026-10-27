#pragma once
#include <Core/KinebaticMath.h>

namespace KBT {
	struct TransformComponent {
	public:
		float3 Translation = { 0.f, 0.f, 0.f };
		float3 Rotation = { 0.f, 0.f, 0.f };
		float3 Scale = { 1.f, 1.f, 1.f };
	};
}