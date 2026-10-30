#include <Renderer/Backend/D3DGraphicsContext.h>

#include <Renderer/Backend/D3DBuffer.h>

namespace KBT::D3D {
	D3DGraphicsContext* gD3DContext = nullptr;

	D3DGraphicsContext::D3DGraphicsContext(HWND hwnd)
		: GraphicsContext(), wnd(hwnd)
	{
		gD3DContext = this;
	}

	D3DGraphicsContext::~D3DGraphicsContext()
	{
		gD3DContext = nullptr;
	}

	bool D3DGraphicsContext::Initialise(const RendererConfig& config)
	{
		vsync_enabled = config.vsync;
		wireframeState = false;
		zbufferState = true;
		alphaBlendState = false;

		isFullScreen = config.fullscreen;
		this->screenHeight = config.screenHeight;
		this->screenWidth = config.screenWidth;

		nearPlane = config.screenNear;
		farPlane = config.screenDepth;

		CreateDevice();
		CreateSwapchain();
		CreateRenderTargetView();
		CreateDepthBuffer();
		CreateStencilBuffer();
		CreateDefaultRasterState();
		CreateDepthlDisableState();
		CreateBlendState();

		KBT_INFO("DirectX11 Launched");

		return true;
	}

	void D3DGraphicsContext::BeginFrame(float r, float g, float b, float a)
	{
		float color[4];

		color[0] = r;
		color[1] = g;
		color[2] = b;
		color[3] = a;

		deviceContext->ClearRenderTargetView(renderTargetView.Get(), color);
		deviceContext->ClearDepthStencilView(depthStencilView.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);

		return;
	}

	void D3DGraphicsContext::EndFrame()
	{
		if (vsync_enabled)
		{
			swapChain->Present(1, 0);
		}
		else
		{
			swapChain->Present(0, 0);
		}

		return;
	}

	ID3D11Device* D3DGraphicsContext::GetDevice()
	{
		return device.Get();
	}

	ID3D11DeviceContext* D3DGraphicsContext::GetDeviceContext()
	{
		return deviceContext.Get();
	}

	XMMATRIX D3DGraphicsContext::GetProjectionMatrix()
	{
		return projectionMatrix;
	}

	XMMATRIX D3DGraphicsContext::GetWorldMatrix()
	{
		return worldMatrix;
	}

	XMMATRIX D3DGraphicsContext::GetOrthoMatrix()
	{
		return orthoMatrix;
	}

	void D3DGraphicsContext::setZBuffer(bool b)
	{
		zbufferState = b;
		if (zbufferState)
		{
			deviceContext->OMSetDepthStencilState(depthStencilState.Get(), 1);
		}
		else
		{
			deviceContext->OMSetDepthStencilState(depthDisabledStencilState.Get(), 1);
		}
	}

	bool D3DGraphicsContext::getZBufferState()
	{
		return zbufferState;
	}

	void D3DGraphicsContext::setAlphaBlending(bool b)
	{
		alphaBlendState = b;

		float blendFactor[4];
		blendFactor[0] = 0.0f;
		blendFactor[1] = 0.0f;
		blendFactor[2] = 0.0f;
		blendFactor[3] = 0.0f;

		if (alphaBlendState)
		{
			deviceContext->OMSetBlendState(alphaEnableBlendingState.Get(), blendFactor, 0xffffffff);
		}
		else
		{
			deviceContext->OMSetBlendState(alphaDisableBlendingState.Get(), blendFactor, 0xffffffff);
		}
	}

	bool D3DGraphicsContext::getAlphaBlendingState()
	{
		return alphaBlendState;
	}

	void D3DGraphicsContext::SetWireframeMode(bool b)
	{
		wireframeState = b;
		if (wireframeState)
		{
			deviceContext->RSSetState(rasterStateWF.Get());
		}
		else
		{
			deviceContext->RSSetState(rasterState.Get());
		}
	}

	bool D3DGraphicsContext::GetWireframeState()
	{
		return wireframeState;
	}

	void D3DGraphicsContext::setBackBufferRenderTarget()
	{
		deviceContext->OMSetRenderTargets(1, renderTargetView.GetAddressOf(), depthStencilView.Get());
		return;
	}

	void D3DGraphicsContext::SetViewport(int width, int height)
	{
		D3D11_VIEWPORT viewport{};
		viewport.Width = static_cast<float>(width);
		viewport.Height = static_cast<float>(height);
		viewport.MinDepth = 0.0f;
		viewport.MaxDepth = 1.0f;
		viewport.TopLeftX = 0.0f;
		viewport.TopLeftY = 0.0f;

		deviceContext->RSSetViewports(1, &viewport);
	}

	void D3DGraphicsContext::resetViewport()
	{
		deviceContext->RSSetViewports(1, &viewport);
		return;
	}

	void D3DGraphicsContext::CreateBufferImpl(Buffer* dest, off_t offset, size_t size, void* src)
	{
		auto d3dBuffer = static_cast<D3DBuffer*>(dest);
		d3dBuffer->SetData(src, size);
	}

	void D3DGraphicsContext::CreateBufferImpl(Buffer* dest, off_t offset, size_t size, std::function<void(void*)> WriterFunct)
	{
		auto d3dBuffer = static_cast<D3DBuffer*>(dest);
		d3dBuffer->SetData(WriterFunct, size);
	}

	void D3DGraphicsContext::CreateDevice()
	{
		D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0 };
		UINT creationFlags = NULL;

		HRESULT hr = CreateDXGIFactory1(
			IID_PPV_ARGS(&pFactory)
		);

		UINT i = 0;
		IDXGIAdapter1* pAdapter;
		std::vector<IDXGIAdapter1*> vAdapters;
		while (pFactory->EnumAdapters1(i, &pAdapter) != DXGI_ERROR_NOT_FOUND) {
			vAdapters.push_back(pAdapter);
			++i;
		}

		SIZE_T MaxSize = 0;
		for (int ap = 0; ap < vAdapters.size(); ap++) {
			DXGI_ADAPTER_DESC1 desc;
			pAdapter = vAdapters[ap];
			pAdapter->GetDesc1(&desc);

			if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
				continue;

			if ((desc.DedicatedVideoMemory > MaxSize) && (D3D11CreateDevice(pAdapter, D3D_DRIVER_TYPE_UNKNOWN, NULL, creationFlags, featureLevels, 2, D3D11_SDK_VERSION, &device, NULL, &deviceContext) == S_OK)) {
				std::wstring outputS = L"D3D11 capable HW: ";
				outputS += desc.Description;
				outputS += '\n';
				OutputDebugStringW(outputS.c_str());
				MaxSize = desc.DedicatedVideoMemory;
			}
		}
		
	}

	void D3DGraphicsContext::CreateSwapchain()
	{
		DXGI_SWAP_CHAIN_DESC swapChainDesc;
		ZeroMemory(&swapChainDesc, sizeof(swapChainDesc));
		swapChainDesc.BufferCount = 1;
		swapChainDesc.BufferDesc.Width = screenWidth;
		swapChainDesc.BufferDesc.Height = screenHeight;
		swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		swapChainDesc.OutputWindow = wnd;
		swapChainDesc.SampleDesc.Count = 1;
		swapChainDesc.SampleDesc.Quality = 0;

		if (isFullScreen) {
			swapChainDesc.Windowed = false;
		}
		else {
			swapChainDesc.Windowed = true;
		}

		swapChainDesc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
		swapChainDesc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
		swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
		swapChainDesc.Flags = 0;

		HRESULT h = pFactory->CreateSwapChain(device.Get(), &swapChainDesc, swapChain.GetAddressOf());
	}

	void D3DGraphicsContext::CreateRenderTargetView()
	{
		ID3D11Texture2D* backBufferPtr;
		swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&backBufferPtr);
		device->CreateRenderTargetView(backBufferPtr, NULL, &renderTargetView);
		backBufferPtr->Release();
		backBufferPtr = 0;
	}

	void D3DGraphicsContext::CreateDepthBuffer()
	{
		D3D11_TEXTURE2D_DESC depthBufferDesc;
		ZeroMemory(&depthBufferDesc, sizeof(depthBufferDesc));
		depthBufferDesc.Width = screenWidth;
		depthBufferDesc.Height = screenHeight;
		depthBufferDesc.MipLevels = 1;
		depthBufferDesc.ArraySize = 1;
		depthBufferDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		depthBufferDesc.SampleDesc.Count = 1;
		depthBufferDesc.SampleDesc.Quality = 0;
		depthBufferDesc.Usage = D3D11_USAGE_DEFAULT;
		depthBufferDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
		depthBufferDesc.CPUAccessFlags = 0;
		depthBufferDesc.MiscFlags = 0;

		device->CreateTexture2D(&depthBufferDesc, NULL, &depthStencilBuffer);
	}

	void D3DGraphicsContext::CreateStencilBuffer()
	{
		D3D11_DEPTH_STENCIL_DESC depthStencilDesc;

		ZeroMemory(&depthStencilDesc, sizeof(depthStencilDesc));
		depthStencilDesc.DepthEnable = true;
		depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;
		depthStencilDesc.StencilEnable = true;
		depthStencilDesc.StencilReadMask = 0xFF;
		depthStencilDesc.StencilWriteMask = 0xFF;
		depthStencilDesc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
		depthStencilDesc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INCR;
		depthStencilDesc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
		depthStencilDesc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
		depthStencilDesc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
		depthStencilDesc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_DECR;
		depthStencilDesc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
		depthStencilDesc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;

		device->CreateDepthStencilState(&depthStencilDesc, &depthStencilState);
		deviceContext->OMSetDepthStencilState(depthStencilState.Get(), 1);

		D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc;
		ZeroMemory(&depthStencilViewDesc, sizeof(depthStencilViewDesc));
		depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		depthStencilViewDesc.Texture2D.MipSlice = 0;

		device->CreateDepthStencilView(depthStencilBuffer.Get(), &depthStencilViewDesc, depthStencilView.GetAddressOf());
		deviceContext->OMSetRenderTargets(1, renderTargetView.GetAddressOf(), depthStencilView.Get());
	}

	void D3DGraphicsContext::CreateDefaultRasterState()
	{
		D3D11_RASTERIZER_DESC rasterDesc;

		rasterDesc.AntialiasedLineEnable = false;
		rasterDesc.CullMode = D3D11_CULL_BACK;
		rasterDesc.DepthBias = 0;
		rasterDesc.DepthBiasClamp = 0.0f;
		rasterDesc.DepthClipEnable = true;
		rasterDesc.FillMode = D3D11_FILL_SOLID;
		rasterDesc.FrontCounterClockwise = true;
		rasterDesc.MultisampleEnable = false;
		rasterDesc.ScissorEnable = false;
		rasterDesc.SlopeScaledDepthBias = 0.0f;

		device->CreateRasterizerState(&rasterDesc, rasterState.GetAddressOf());
		deviceContext->RSSetState(rasterState.Get());

		rasterDesc.FillMode = D3D11_FILL_WIREFRAME;
		device->CreateRasterizerState(&rasterDesc, rasterStateWF.GetAddressOf());

		viewport.Width = (float)screenWidth;
		viewport.Height = (float)screenHeight;
		viewport.MinDepth = 0.0f;
		viewport.MaxDepth = 1.0f;
		viewport.TopLeftX = 0.0f;
		viewport.TopLeftY = 0.0f;

		deviceContext->RSSetViewports(1, &viewport);

		FOV = (float)XM_PI / 4.0f;
		screenAspect = (float)screenWidth / (float)screenHeight;

		projectionMatrix = XMMatrixPerspectiveFovLH(FOV, screenAspect, nearPlane, farPlane);

		worldMatrix = XMMatrixIdentity();

		orthoMatrix = XMMatrixOrthographicLH((float)screenWidth, (float)screenHeight, nearPlane, farPlane);
	}

	void D3DGraphicsContext::CreateDepthlDisableState()
	{
		D3D11_DEPTH_STENCIL_DESC depthDisabledStencilDesc;

		ZeroMemory(&depthDisabledStencilDesc, sizeof(depthDisabledStencilDesc));

		depthDisabledStencilDesc.DepthEnable = false;
		depthDisabledStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		depthDisabledStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;
		depthDisabledStencilDesc.StencilEnable = true;
		depthDisabledStencilDesc.StencilReadMask = 0xFF;
		depthDisabledStencilDesc.StencilWriteMask = 0xFF;
		depthDisabledStencilDesc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
		depthDisabledStencilDesc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INCR;
		depthDisabledStencilDesc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
		depthDisabledStencilDesc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
		depthDisabledStencilDesc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
		depthDisabledStencilDesc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_DECR;
		depthDisabledStencilDesc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
		depthDisabledStencilDesc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;

		device->CreateDepthStencilState(&depthDisabledStencilDesc, depthDisabledStencilState.GetAddressOf());
	}

	void D3DGraphicsContext::CreateBlendState()
	{
		D3D11_BLEND_DESC blendStateDescription;
		ZeroMemory(&blendStateDescription, sizeof(D3D11_BLEND_DESC));

		blendStateDescription.RenderTarget[0].BlendEnable = TRUE;
		blendStateDescription.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
		blendStateDescription.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		blendStateDescription.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
		blendStateDescription.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
		blendStateDescription.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
		blendStateDescription.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
		blendStateDescription.RenderTarget[0].RenderTargetWriteMask = 0x0f;
		device->CreateBlendState(&blendStateDescription
			, alphaEnableBlendingState.GetAddressOf());

		blendStateDescription.RenderTarget[0].BlendEnable = FALSE;
		device->CreateBlendState(&blendStateDescription, alphaDisableBlendingState.GetAddressOf());
	}
}