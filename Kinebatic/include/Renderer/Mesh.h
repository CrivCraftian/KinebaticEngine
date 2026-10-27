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

	struct TriangleMesh : public Mesh {
		TriangleMesh() {
			m_Vertices.push_back({{ 0.f, 0.5f, 0.f }, {}, { 0.5f, 1.f }});
			m_Vertices.push_back({{ 0.5f, 0.f, 0.f }, {}, { 1.f, 0.f }});
			m_Vertices.push_back({{ -0.5f, 0.f, 0.f}, {}, { 0.f, 0.f }});

			m_indices = { 0, 1, 2 };
		}
	};
}