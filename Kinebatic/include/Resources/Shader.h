#pragma once
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <Resources/Resource.h>

namespace KBT {
	class Shader : public Resource {
	public:
		explicit Shader(std::string stem) : Resource(std::move(stem)) {}
		~Shader() override { if (IsLoaded()) { Unload(); } }

		void Use() const { glUseProgram(m_program); };
		void SetMat4(const char* name, const glm::mat4& m) const;

	protected:
		void Load(const VirtualFileSystem& vfs) override;
		void Unload() override;

	private:
		GLuint Compile(GLenum type, const char* src);

		GLuint m_program;
	};
}