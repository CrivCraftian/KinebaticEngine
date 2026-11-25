#pragma once

#include <Renderer/GraphicsContext.h>

namespace KBT {
	class GLGraphicsContext : public GraphicsContext {
	public:
		bool Initialise(const RendererConfig& config) override;
		void BeginFrame(float r, float g, float b, float a) override;
		void EndFrame() override;

		float GetAspect() const override;
		void SetViewport(int width, int height) override;
		void Draw(const Mesh& mesh, const Shader& shader, const glm::mat4& mvp);

	private:
		int m_width = 1, m_height = 1;
	};
}