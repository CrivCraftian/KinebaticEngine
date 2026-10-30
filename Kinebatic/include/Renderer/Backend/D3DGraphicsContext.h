#pragma once

#include <Renderer/GraphicsContext.h>
#include <vector>
#include <string>

#include <d3d11.h>
#include <dxgi.h>
#include <DirectXMath.h>
#include <wrl/client.h>

using namespace DirectX;

namespace KBT::D3D {
	class D3DGraphicsContext;

	extern D3DGraphicsContext* gD3DContext;

	class D3DGraphicsContext final : public GraphicsContext {
	public:
		void* operator new(size_t i) {
			return _mm_malloc(i, 16);
		}

		void operator delete(void* p) {
			_mm_free(p);
		}

		explicit D3DGraphicsContext(HWND hwnd);
		~D3DGraphicsContext() override;

		bool Initialise(const RendererConfig& config) override;
	
		void BeginFrame(float r, float g, float b, float a) override;
		void EndFrame() override;

		ID3D11Device* GetDevice();
		ID3D11DeviceContext* GetDeviceContext();

		XMMATRIX GetProjectionMatrix();
		XMMATRIX GetWorldMatrix();
		XMMATRIX GetOrthoMatrix();

		void setZBuffer(bool b);
		bool getZBufferState();


		void setAlphaBlending(bool b);
		bool getAlphaBlendingState();

		void SetWireframeMode(bool b);
		bool GetWireframeState();

		void setBackBufferRenderTarget();
		void SetViewport(int width, int height) override;
		void resetViewport();

	protected:
		virtual void CreateBufferImpl(Buffer* dest, off_t offset, size_t size, void* src) final override;
		virtual void CreateBufferImpl(Buffer* dest, off_t offset, size_t size, std::function<void(void*)> WriterFunct) final override;

	private:
		void CreateDevice();
		void CreateSwapchain();
		void CreateRenderTargetView();
		void CreateDepthBuffer();
		void CreateStencilBuffer();
		void CreateDefaultRasterState();
		void CreateDepthlDisableState();
		void CreateBlendState();

		bool vsync_enabled;
		bool wireframe_enabled;
		
		bool zbufferState;
		bool wireframeState;
		bool alphaBlendState;

		bool isFullScreen;
		HWND wnd = nullptr;
		int screenHeight;
		int screenWidth;
		float FOV;
		float screenAspect;
		float nearPlane;
		float farPlane;

		Microsoft::WRL::ComPtr <IDXGIFactory1> pFactory;
		Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain;
		Microsoft::WRL::ComPtr <ID3D11Device> device;
		Microsoft::WRL::ComPtr <ID3D11DeviceContext> deviceContext;
		Microsoft::WRL::ComPtr <ID3D11RenderTargetView> renderTargetView;
		Microsoft::WRL::ComPtr <ID3D11Texture2D> depthStencilBuffer;
		Microsoft::WRL::ComPtr <ID3D11DepthStencilState> depthStencilState;
		Microsoft::WRL::ComPtr <ID3D11DepthStencilView> depthStencilView;
		Microsoft::WRL::ComPtr <ID3D11RasterizerState> rasterState;
		Microsoft::WRL::ComPtr <ID3D11RasterizerState> rasterStateWF;
		XMMATRIX projectionMatrix;
		XMMATRIX worldMatrix;
		XMMATRIX orthoMatrix;
		Microsoft::WRL::ComPtr < ID3D11DepthStencilState> depthDisabledStencilState;
		Microsoft::WRL::ComPtr < ID3D11BlendState> alphaEnableBlendingState;
		Microsoft::WRL::ComPtr < ID3D11BlendState> alphaDisableBlendingState;
		D3D11_VIEWPORT viewport;
	};
}