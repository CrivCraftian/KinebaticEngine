#include <Renderer/RendererFactory.h>
#include <Window.h>
#include <Renderer/Backend/GLGraphicsContext.h>

namespace KBT {
	std::unique_ptr<GraphicsContext> RendererFactory::Create(Window& window)
	{
		return std::make_unique<GLGraphicsContext>();
	}
}