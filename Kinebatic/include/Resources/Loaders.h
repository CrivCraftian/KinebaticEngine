#pragma once

#include <tiny_obj_loader.h>


#include <glm/glm.hpp>
#include <cstddef>
#include <cstdint>

namespace KBT {
	// Engine structs for primative data structures
	struct Vertex {
		glm::vec3 position;
		glm::vec3 normal;
		glm::vec2 uv;
	};

	struct MeshData {
		std::vector<Vertex> vertices;
		std::vector<uint32_t> indices;
	};

	struct ImageData {
		int width = 0, height = 0, channels = 0;
		std::vector<uint8_t> pixels;
	};

	MeshData ParseOBJ(const std::string& text);
	MeshData LoadMeshData(const std::string& path, const std::string& text);
	
	ImageData LoadImageData(const std::string& path, const std::vector<std::byte>& bytes);
}