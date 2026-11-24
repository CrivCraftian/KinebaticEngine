#pragma once

#include <tiny_obj_loader.h>

#include <glm/glm.hpp>
#include <cstddef>
#include <cstdint>

namespace KBT {
	struct Vertex {
		glm::vec3 position;
		glm::vec3 normal;
		glm::vec2 uv;
	};

	struct MeshData {
		std::vector<Vertex> vertices;
		std::vector<uint32_t> indices;
	};

	MeshData ParseOBJ(const std::string& text);
	MeshData LoadMeshData(const std::string& path, const std::string& text);
}