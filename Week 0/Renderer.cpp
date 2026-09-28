#include "Renderer.h"

Renderer::Renderer()
{
	m_factory = nullptr;
	m_device = nullptr;
	m_commandQueue = nullptr;
	m_swapChain = nullptr;
	m_rtvHeap = nullptr;
	for (int count = 0; count < m_frameCount; count++)
	{
		m_renderTargets[count] = nullptr;
	}
	m_commandAllocator = nullptr;
	m_commandList = nullptr;
	m_fence = nullptr;
	m_fenceEvent = nullptr;
	m_fenceValue = 0;
	m_frameIndex = 0;
	m_rtvDescriptorSize = 0;
	m_initialized = false;
	memset(m_bgColor, 0, sizeof(float) * 4);
	m_viewPort = {};
	m_scissorRect = {};
}

Renderer::~Renderer()
{
	Destroy();
}

void Renderer::ConfigurePipeline(bool _useWarpDevice, HWND _hwnd, int _wWidth, int _wHeight)
{
	UINT dxgiFactoryFlags = EnableDebugLayer();
	M_ASSERT(SUCCEEDED(CreateDXGIFactory2(dxgiFactoryFlags, IID_PPV_ARGS(&m_factory))), "Failed to create DXGI factory.");
	CreateDevice(_useWarpDevice);
	CreateCommandQueue();
	CreateSwapChain(_hwnd, _wWidth, _wHeight);
	CreateRenderTargetView();
	CreateCommands();
	CreateFence();
	CreateViewPort(_wWidth, _wHeight);

	m_factory->MakeWindowAssociation(_hwnd, DXGI_MWA_NO_ALT_ENTER);
	m_initialized = true;
}

UINT Renderer::EnableDebugLayer()
{
	UINT dxgiFactoryFlags = 0;

#if defined(_DEBUG)
	ComPtr<ID3D12Debug> debugController;
	if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debugController))))
	{
		debugController->EnableDebugLayer();
		dxgiFactoryFlags |= DXGI_CREATE_FACTORY_DEBUG;
	}
#endif

	return dxgiFactoryFlags;
}

void Renderer::CreateDevice(bool _useWarpDevice)
{
	if (_useWarpDevice)
	{
		ComPtr<IDXGIAdapter> warpAdapter;
		M_ASSERT(SUCCEEDED(m_factory->EnumWarpAdapter(IID_PPV_ARGS(&warpAdapter))), "Failed to create WARP adapter.");
		M_ASSERT(SUCCEEDED(D3D12CreateDevice(warpAdapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&m_device))), "Failed to create WARP device.");
		
	}
	else
	{
		ComPtr<IDXGIAdapter1> hardwareAdapter;
		GetHardwareAdapter(m_factory.Get(), &hardwareAdapter);
		M_ASSERT(SUCCEEDED(D3D12CreateDevice(hardwareAdapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&m_device))),
			"Failed to Create hardware device.");

	}
}

void Renderer::GetHardwareAdapter(_In_ IDXGIFactory1* _factory,
								  _Outptr_result_maybenull_ IDXGIAdapter1** _adapter,
								  bool reqHighPerfAdapter)
{
	*_adapter = nullptr;

	ComPtr<IDXGIAdapter1> adapter;
	ComPtr<IDXGIFactory6> factory6;
	if (SUCCEEDED(_factory->QueryInterface(IID_PPV_ARGS(&factory6))))
	{
		DXGI_GPU_PREFERENCE gpuPref = DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE;
		if (!reqHighPerfAdapter) gpuPref = DXGI_GPU_PREFERENCE_UNSPECIFIED;
		for (UINT adapterIndex = 0; 
			SUCCEEDED(factory6->EnumAdapterByGpuPreference(adapterIndex, 
														   gpuPref, 
														   IID_PPV_ARGS(&adapter)));
			++adapterIndex)
		{
			DXGI_ADAPTER_DESC1 desc;
			adapter->GetDesc1(&desc);
			if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) continue;
			if (SUCCEEDED(D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_11_0, _uuidof(ID3D12Device), nullptr))) break;
		}
	}

	if (adapter.Get() == nullptr)
	{
		for (UINT adapterIndex = 0; SUCCEEDED(_factory->EnumAdapters1(adapterIndex, &adapter)); ++adapterIndex)
		{
			DXGI_ADAPTER_DESC1 desc;
			adapter->GetDesc1(&desc);
			if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) continue;
			if (SUCCEEDED(D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_11_0, _uuidof(ID3D12Device), nullptr))) break;
		}
	}

	*_adapter = adapter.Detach();
}

void Renderer::CreateCommandQueue()
{
	D3D12_COMMAND_QUEUE_DESC queueDesc = {};
	queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
	queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
	
	M_ASSERT(SUCCEEDED(m_device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_commandQueue))), "Failed to create command queue.");
}

void Renderer::CreateSwapChain(HWND _hwnd, int _wWidth, int _wHeight)
{
	DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};
	swapChainDesc.BufferCount = m_frameCount;
	swapChainDesc.Width = _wWidth;
	swapChainDesc.Height = _wHeight;
	swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
	swapChainDesc.SampleDesc.Count = 1;

	ComPtr<IDXGISwapChain1> swapChain;
	M_ASSERT(SUCCEEDED(m_factory->CreateSwapChainForHwnd(
		m_commandQueue.Get(),
		_hwnd,
		&swapChainDesc,
		nullptr,
		nullptr,
		&swapChain)), "Failed to create swap chain.");
	M_ASSERT(SUCCEEDED(swapChain.As(&m_swapChain)), "Failed to cast swap chain.");
	m_frameIndex = m_swapChain->GetCurrentBackBufferIndex();
}

void Renderer::CreateRenderTargetView()
{
	D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};
	rtvHeapDesc.NumDescriptors = m_frameCount;
	rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	rtvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

	M_ASSERT(SUCCEEDED(m_device->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&m_rtvHeap)))
		, "Failed to create RTV descriptor heap.");
	m_rtvDescriptorSize = m_device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

	CD3DX12_CPU_DESCRIPTOR_HANDLE rtvHandle(m_rtvHeap->GetCPUDescriptorHandleForHeapStart());
	for (UINT n = 0; n < m_frameCount; n++)
	{
		M_ASSERT(SUCCEEDED(m_swapChain->GetBuffer(n, IID_PPV_ARGS(&m_renderTargets[n]))), "Failed to get buffer from swap chain.");
		m_device->CreateRenderTargetView(m_renderTargets[n].Get(), nullptr, rtvHandle);
		rtvHandle.Offset(1, m_rtvDescriptorSize);
	}
}

void Renderer::CreateCommands()
{
	M_ASSERT(SUCCEEDED(m_device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&m_commandAllocator))),
		"Failed to create command allocator.");

	M_ASSERT(SUCCEEDED(m_device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, m_commandAllocator.Get(), nullptr, IID_PPV_ARGS(&m_commandList))),
		"Failed to create command list.");
	
	M_ASSERT(SUCCEEDED(m_commandList->Close()), "Failed to close command list.");
}

void Renderer::CreateFence()
{
	M_ASSERT(SUCCEEDED(m_device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_fence))), "Failed to create fence.");

	m_fenceEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
	M_ASSERT(m_fenceEvent != nullptr, "Failed to create fence event.");
}

void Renderer::Render(IRenderable* _renderable, XMMATRIX _viewProj)
{
	if (!m_initialized) return;

	PopulateCommandList(_renderable, _viewProj);
	ID3D12CommandList* ppCommandLists[] = { m_commandList.Get() };
	m_commandQueue->ExecuteCommandLists(_countof(ppCommandLists), ppCommandLists);
	M_ASSERT(SUCCEEDED(m_swapChain->Present(1, 0)), "Failed to present swap chain.");

	WaitForPreviousFrame();
}

void Renderer::Destroy()
{
	WaitForPreviousFrame();
	CloseHandle(m_fenceEvent);
}

void Renderer::PopulateCommandList(IRenderable* _renderable, XMMATRIX _viewProj)
{
	M_ASSERT(SUCCEEDED(m_commandAllocator->Reset()), "Failed to reset command allocator.");
	M_ASSERT(SUCCEEDED(m_commandList->Reset(m_commandAllocator.Get(), _renderable->GetShader()->GetPipelineState().Get())), "Failed to reset command list.");
	
	auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(m_renderTargets[m_frameIndex].Get(),
		D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
	m_commandList->ResourceBarrier(1, &barrier);

	CD3DX12_CPU_DESCRIPTOR_HANDLE rtvHandle(m_rtvHeap->GetCPUDescriptorHandleForHeapStart(), m_frameIndex, m_rtvDescriptorSize);
	m_commandList->OMSetRenderTargets(1, &rtvHandle, FALSE, nullptr);
	m_commandList->RSSetViewports(1, &m_viewPort);
	m_commandList->RSSetScissorRects(1, &m_scissorRect);

	_renderable->GetShader()->SetPipelineState(m_commandList.Get(), m_frameIndex);
	m_commandList->ClearRenderTargetView(rtvHandle, m_bgColor, 0, nullptr);
	_renderable->Render(m_commandList.Get(), _viewProj);

	barrier = CD3DX12_RESOURCE_BARRIER::Transition(m_renderTargets[m_frameIndex].Get(),
		D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);

	m_commandList->ResourceBarrier(1, &barrier);

	M_ASSERT(SUCCEEDED(m_commandList->Close()), "Failed to close command list.");
}

void Renderer::WaitForPreviousFrame()
{
	const UINT64 fence = m_fenceValue;
	M_ASSERT(SUCCEEDED(m_commandQueue->Signal(m_fence.Get(), fence)), "Failed to signal fence.");
	m_fenceValue++;
	
	if (m_fence->GetCompletedValue() < fence)
	{
		M_ASSERT(SUCCEEDED(m_fence->SetEventOnCompletion(fence, m_fenceEvent)), "Failed to set event on completion.");
		WaitForSingleObject(m_fenceEvent, INFINITE);
	}
	m_frameIndex = m_swapChain->GetCurrentBackBufferIndex();
}

void Renderer::CreateViewPort(int _wWidth, int _wHeight)
{
	m_viewPort = CD3DX12_VIEWPORT(0.0f, 0.0f, static_cast<float>(_wWidth), static_cast<float>(_wHeight));
	m_scissorRect = CD3DX12_RECT(0, 0, static_cast<LONG>(_wWidth), static_cast<LONG>(_wHeight));
}