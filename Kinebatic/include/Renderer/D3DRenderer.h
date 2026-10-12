#pragma once

#include <Renderer/Renderer.h>
#include <vector>
#include <string>

#include <d3d11.h>
#include <dxgi.h>
#include <DirectXMath.h>
#include <wrl/client.h>

using namespace DirectX;

namespace KBT {
	class D3DRenderer final : public Renderer {
	public:
		void* operator new(size_t i) {
			return _mm_malloc(i, 16);
		}

		void operator delete(void* p) {
			_mm_free(p);
		}

		explicit D3DRenderer(HWND hwnd);
		~D3DRenderer() override;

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

	private:
		void CreateDevice();
		void CreateSwapchain();
		void CreateRenderTargetView();
		void CreateDepthBuffer();
		void CreateStencilBuffer();
		void CreateDefaultRasterState();
		void CreateDepthlDisableState();
		void CreateBlendState();

	protected:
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

		IDXGIFactory1* pFactory;
		IDXGISwapChain* swapChain;
		ID3D11Device* device;
		ID3D11DeviceContext* deviceContext;
		ID3D11RenderTargetView* renderTargetView;
		ID3D11Texture2D* depthStencilBuffer;
		ID3D11DepthStencilState* depthStencilState;
		ID3D11DepthStencilView* depthStencilView;
		ID3D11RasterizerState* rasterState;
		ID3D11RasterizerState* rasterStateWF;
		XMMATRIX projectionMatrix;
		XMMATRIX worldMatrix;
		XMMATRIX orthoMatrix;
		ID3D11DepthStencilState* depthDisabledStencilState;
		ID3D11BlendState* alphaEnableBlendingState;
		ID3D11BlendState* alphaDisableBlendingState;
		D3D11_VIEWPORT viewport;
	};
}