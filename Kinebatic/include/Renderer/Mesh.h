#pragma once
#include <Core/KinebaticMath.h>

#include <vector>

namespace KBT {
	struct Vertex {
		float3 position;
		float3 normal;
		float2 texCoord;
	};

	struct Mesh {
		std::vector<Vertex> m_Vertices;
		std::vector<std::uint32_t> m_indices;
	};
}