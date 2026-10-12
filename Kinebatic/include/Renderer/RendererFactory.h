#pragma once

#include <Window.h>

#include <memory>
#include <Renderer/Renderer.h>

namespace KBT {
	class RendererFactory {
	public:
		static std::unique_ptr<Renderer> Create(Window& window);
	};
}