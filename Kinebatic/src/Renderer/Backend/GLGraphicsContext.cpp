#include <Renderer/Backend/GLGraphicsContext.h>
#include <glad/glad.h>
#include <SDL3/SDL.h>

#include <Resources/Shader.h>

namespace KBT {
	// Initialises OpenGL using SDL (For 3D)
	bool GLGraphicsContext::Initialise(const RendererConfig& config)
	{
		if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) return false;
		SetViewport(config.screenWidth, config.screenHeight);
		glEnable(GL_DEPTH_TEST);

		return true;
	}

	// Clears frame and sets inputted colour
	void GLGraphicsContext::BeginFrame(float r, float g, float b, float a)
	{
		glClearColor(r, g, b, a);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void GLGraphicsContext::EndFrame()
	{
	}

	// Returns aspect
	float GLGraphicsContext::GetAspect() const
	{
		return m_height > 0 ? static_cast<float>(m_width) / m_height : 1.f;
	}

	// Sets the viewport to the given screen width and height
	void GLGraphicsContext::SetViewport(int width, int height)
	{
		m_width = width; m_height = height;
		glViewport(0, 0, width, height);
	}

	// Will be a universal draw function, Used by rendering systems that interface with the scene directly
	void GLGraphicsContext::Draw(const Mesh& mesh, const Shader& shader, const glm::mat4& mvp)
	{
		shader.Use();
		shader.SetMat4("uMVP", mvp);
		mesh.Bind();
		glDrawElements(GL_TRIANGLES, mesh.IndexCount(), GL_UNSIGNED_INT, nullptr);
	}
}