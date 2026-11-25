#include <Renderer/Backend/GLGraphicsContext.h>
#include <glad/glad.h>
#include <SDL3/SDL.h>

#include <Resources/Shader.h>

namespace KBT {
	bool GLGraphicsContext::Initialise(const RendererConfig& config)
	{
		if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) return false;
		glViewport(0, 0, config.screenWidth, config.screenHeight);
		glEnable(GL_DEPTH_TEST);

		return true;
	}

	void GLGraphicsContext::BeginFrame(float r, float g, float b, float a)
	{
		glClearColor(r, g, b, a);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void GLGraphicsContext::EndFrame()
	{
	}

	void GLGraphicsContext::SetViewport(int width, int height)
	{
		glViewport(0, 0, width, height);
	}

	void GLGraphicsContext::Draw(const Mesh& mesh, const Shader& shader, const glm::mat4& mvp)
	{
		shader.Use();
		shader.SetMat4("uMVP", mvp);
		mesh.Bind();
		glDrawElements(GL_TRIANGLES, mesh.IndexCount(), GL_UNSIGNED_INT, nullptr);
	}
}