#pragma once
#include <vector>
#include <glm/glm.hpp>

#include <glad/glad.h>

#include <Macros.h>

#include <Resources/Resource.h>

namespace KBT {
	class Mesh : public Resource {
	public:
		explicit Mesh(std::string path) : Resource(std::move(path)) {};
		~Mesh() override {
			if (IsLoaded()) Unload();};

		DISABLE_COPY_AND_MOVE(Mesh);

		void Bind() const { glBindVertexArray(m_vao); };
		GLsizei IndexCount() const { return m_indexCount; }

	protected:
		void Load(const VirtualFileSystem& vfs) override;
		void Unload() override;

	private:
		GLuint m_vao = 0, m_vbo = 0, m_ebo = 0;
		GLsizei m_indexCount = 0;
	};
}