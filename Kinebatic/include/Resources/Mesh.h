#pragma once
#include <vector>
#include <glm/glm.hpp>

#include <glad/glad.h>

#include <Core.h>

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

	class Mesh {
	public:
		explicit Mesh(const MeshData& data);
		~Mesh();

		DISABLE_COPY_AND_MOVE(Mesh);

		void Bind() const { glBindVertexArray(m_vao); };
		GLsizei IndexCount() const { return m_indexCount; }

	private:
		GLuint m_vao = 0, m_vbo = 0, m_ebo = 0;
		GLsizei m_indexCount = 0;
	};
}