#include <Resources/Shader.h>
#include <KBTpch.h>

namespace KBT {
	Shader::Shader(const char* vertSrc, const char* fragSrc)
	{
		GLuint vs = Compile(GL_VERTEX_SHADER, vertSrc);
		GLuint fs = Compile(GL_FRAGMENT_SHADER, fragSrc);

		m_program = glCreateProgram();
		glAttachShader(m_program, vs);
		glAttachShader(m_program, fs);
		glLinkProgram(m_program);

		GLint ok;
		glGetProgramiv(m_program, GL_LINK_STATUS, &ok);
		if (!ok) {
			char log[512];
			glGetProgramInfoLog(m_program, 512, nullptr, log);
			throw std::runtime_error(log);
		}

		glDeleteShader(vs);
		glDeleteShader(fs);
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
}