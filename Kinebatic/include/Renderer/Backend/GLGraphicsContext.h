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
		void DrawMesh(const Mesh& mesh, const Material& mat, const glm::mat4& model);
		void SetFrame(const FrameData& f) { m_frame = f; };

		void ApplySettings(const WindowSettings& window) override;

	private:
		FrameData m_frame;

		int m_width = 1, m_height = 1;
	};
}