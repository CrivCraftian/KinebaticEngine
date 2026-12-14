#include <Resources/Shader.h>
#include <KBTpch.h>
#include <glm/gtc/type_ptr.hpp>

namespace KBT {
	void Shader::SetMat4(const char* name, const glm::mat4& m) const
	{
		GLint loc = glGetUniformLocation(m_program, name);
		glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(m));
	}

	void Shader::SetMat3(const char* name, const glm::mat3& m) const
	{
		GLint loc = glGetUniformLocation(m_program, name);
		glUniformMatrix3fv(loc, 1, GL_FALSE, glm::value_ptr(m));
	}

	void Shader::SetVec3(const char* name, const glm::vec3& v) const {
		GLint loc = glGetUniformLocation(m_program, name);
		glUniform3fv(loc, 1, glm::value_ptr(v));
	}

	void Shader::SetInt(const char* name, const int i) const
	{
		GLint loc = glGetUniformLocation(m_program, name);
		glUniform1i(loc, i);
	}

	GLuint Shader::Compile(GLenum type, const char* src)
	{
		GLuint s = glCreateShader(type);
		glShaderSource(s, 1, &src, nullptr);
		glCompileShader(s);

		GLint ok;
		glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
		if (!ok) {
			char log[512];
			glGetShaderInfoLog(s, 512, nullptr, log);
			glDeleteShader(s);
			throw std::runtime_error(log);
		}

		return s;
	}

	// Shaders load differently since they have seperate components
	// The resource manager takes this into account
	void Shader::Load(const VirtualFileSystem& vfs)
	{
		const std::string vertSrc = vfs.ReadText(path() + ".vert");
		const std::string fragSrc = vfs.ReadText(path() + ".frag");

		GLuint vs = Compile(GL_VERTEX_SHADER, vertSrc.c_str());
		GLuint fs = 0;
		try { fs = Compile(GL_FRAGMENT_SHADER, fragSrc.c_str()); }
		catch (...) { glDeleteShader(vs); throw; }

		GLuint program = glCreateProgram();
		glAttachShader(program, vs);
		glAttachShader(program, fs);
		glLinkProgram(program);

		glDeleteShader(vs);
		glDeleteShader(fs);

		GLint ok;
		glGetProgramiv(program, GL_LINK_STATUS, &ok);
		if (!ok) {
			char log[512];
			glGetProgramInfoLog(program, 512, nullptr, log);
			glDeleteProgram(program);
			throw std::runtime_error(log);
		}
		m_program = program;
	}

	void Shader::Unload()
	{
		glDeleteProgram(m_program);
		m_program = 0;
	}
}