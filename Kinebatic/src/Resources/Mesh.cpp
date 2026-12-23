#include <Resources/Mesh.h>
#include <Resources/Loaders.h>

namespace KBT {
	// As an example here, the approach of unloading and loading is clear
	// The resource always exists but is only loaded when requested
	// Preferrably on scene init
	// Although they can be loaded mid scene
	void Mesh::Load(const VirtualFileSystem& vfs)
	{
		// OpenGL specific data loading
		MeshData data = LoadMeshData(path(), vfs.ReadText(path()));

		glGenVertexArrays(1, &m_vao);
		glGenBuffers(1, &m_vbo);
		glGenBuffers(1, &m_ebo);

		glBindVertexArray(m_vao);

		glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
		glBufferData(GL_ARRAY_BUFFER, data.vertices.size() * sizeof(Vertex), data.vertices.data(), GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.indices.size() * sizeof(uint32_t), data.indices.data(), GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));

		glBindVertexArray(0);

		m_indexCount = static_cast<GLsizei>(data.indices.size());
	}

	void Mesh::Unload()
	{
		glDeleteBuffers(1, &m_vbo);
		glDeleteBuffers(1, &m_ebo);
		glDeleteVertexArrays(1, &m_vao);

		m_vao = m_vbo = m_ebo = 0;
		m_indexCount = 0;
	}
}