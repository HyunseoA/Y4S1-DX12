#include "Renderer.h"

Renderer::Renderer()
{
	m_factory = nullptr;
	m_device = nullptr;
}

Renderer::~Renderer()
{
}

void Renderer::ConfigurePipeline(bool _useWarpDevice)
{
	UINT dxgiFactoryFlags = EnableDebugLayer();
	M_ASSERT(SUCCEEDED(CreateDXGIFactory2(dxgiFactoryFlags, IID_PPV_ARGS(&m_factory))), "Failed to create DXGI factory.");
	CreateDevice(_useWarpDevice);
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
