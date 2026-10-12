#include <Renderer/RendererFactory.h>
#include <Window.h>

#ifdef KBT_RENDERER_D3D11
	#include <Renderer/D3DRenderer.h>
#endif

namespace KBT {
	std::unique_ptr<Renderer> RendererFactory::Create(Window& window)
	{
#ifdef KBT_RENDERER_D3D11
		return std::make_unique<D3DRenderer>(window.GetHandle());
#endif
	}
}