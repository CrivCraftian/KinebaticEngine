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
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);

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
	void GLGraphicsContext::DrawMesh(const Mesh& mesh, const Material& mat, const glm::mat4& model)
	{
		const Shader& s = *mat.shader;

		s.Use();
		s.SetMat4("uModel", model);
		s.SetMat4("uViewProj", m_frame.viewProj);
		s.SetMat3("uNormalMat", glm::transpose(glm::inverse(glm::mat3(model))));
		s.SetVec3("uLightDir", m_frame.lightDir);
		s.SetVec3("uLightColour", m_frame.lightColour);
		s.SetVec3("uAmbient", m_frame.ambient);
		s.SetVec3("uTint", mat.tint);

		const bool hasTex = mat.albedo && mat.albedo->IsLoaded();
		s.SetInt("uHasAlbedo", hasTex ? 1 : 0);
		if (hasTex) {
			mat.albedo->Bind(0);
			s.SetInt("uAlbedo", 0);
		}

		mesh.Bind();
		glDrawElements(GL_TRIANGLES, mesh.IndexCount(), GL_UNSIGNED_INT, nullptr);
	}

	void GLGraphicsContext::ApplySettings(const WindowSettings& window)
	{
		SetViewport(window.width, window.height);
	}
}