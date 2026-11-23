#include <Renderer/Backend/GLGraphicsContext.h>
#include <glad/glad.h>
#include <SDL3/SDL.h>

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
}