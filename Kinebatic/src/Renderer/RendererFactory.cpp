#include <Renderer/RendererFactory.h>
#include <Window.h>

#ifdef KBT_RENDERER_D3D11
	#include <Renderer/Backend/D3DGraphicsContext.h>
#endif

using namespace KBT::D3D;

namespace KBT {
	std::unique_ptr<GraphicsContext> RendererFactory::Create(Window& window)
	{
#ifdef KBT_RENDERER_D3D11
		return std::make_unique<D3DGraphicsContext>(window.GetHandle());
#endif
	}
}