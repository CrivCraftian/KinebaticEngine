#pragma once

#include <Renderer/GraphicsContext.h>

namespace KBT {
	class GLGraphicsContext : public GraphicsContext {
	public:
		bool Initialise(const RendererConfig& config) override;
		void BeginFrame(float r, float g, float b, float a) override;
		void EndFrame() override;

		void SetViewport(int width, int height) override;
	};
}