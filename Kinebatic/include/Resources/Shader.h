#pragma once
#include <glad/glad.h>
#include <Resources/Resource.h>

namespace KBT {
	class Shader {
	public:
		Shader(const char* vertSrc, const char* fragSrc);

	private:
		GLuint Compile(GLenum type, const char* src);

		GLuint m_program;
	};
}