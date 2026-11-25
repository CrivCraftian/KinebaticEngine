#include <Resources/Loaders.h>
#include <filesystem>

namespace KBT {
	// Parses OBJ data to a MeshData struct, stored inside the mesh resource
	MeshData ParseOBJ(const std::string& text)
	{
		// Using tinyobjloader
		tinyobj::ObjReader reader;
		if (!reader.ParseFromString(text, "")) {
			throw std::runtime_error("OBJ parse failed" + reader.Error());
		}

		const auto& attrib = reader.GetAttrib();
		MeshData out;
		bool missingNormals = false;

		for (const auto& shape : reader.GetShapes()) {
			for (const auto& idx : shape.mesh.indices) {
				Vertex v{};

				v.position = { attrib.vertices[3 * idx.vertex_index + 0],
								attrib.vertices[3 * idx.vertex_index + 1],
								attrib.vertices[3 * idx.vertex_index + 2] };
				if (idx.normal_index >= 0) {
					v.normal = { attrib.normals[3 * idx.vertex_index + 0],
									attrib.normals[3 * idx.vertex_index + 1],
									attrib.normals[3 * idx.vertex_index + 2] };
				}
				else {
					missingNormals = true;
				}

				if (idx.texcoord_index >= 0) {
					v.uv = { attrib.texcoords[2 * idx.texcoord_index + 0],
								attrib.texcoords[2 * idx.texcoord_index + 1] };
				}

				out.indices.push_back(static_cast<uint32_t>(out.vertices.size()));
				out.vertices.push_back(v);
			}
		}
		
		// Corrects for missing normals
		// Applies cross product. Useful just in case.
		if (missingNormals) {
			for (size_t i = 0; i + 2 < out.vertices.size(); i += 3) {
				glm::vec3 n = glm::normalize(glm::cross(out.vertices[i + 1].position - out.vertices[i].position, out.vertices[i + 2].position - out.vertices[i].position));
				out.vertices[i].normal = out.vertices[i + 1].normal = out.vertices[i + 2].normal = n;

			}
		}

		return out;
	}

	// Universal load mesh function
	// Automatically redirects to the relevant loader
	// For now I'll stick with .obj files
	MeshData LoadMeshData(const std::string& path, const std::string& text)
	{
		const auto ext = std::filesystem::path(path).extension().string();
		if (ext == ".obj") return ParseOBJ(text);
		throw std::runtime_error("Unsupported mesh format: " + path);
	}
}