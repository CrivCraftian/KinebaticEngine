#pragma once

#include <Window.h>

#include <memory>
#include <Renderer/GraphicsContext.h>

namespace KBT {
	class RendererFactory {
	public:
		static std::unique_ptr<GraphicsContext> Create(Window& window);
	};
}