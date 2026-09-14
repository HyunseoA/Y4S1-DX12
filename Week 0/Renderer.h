#pragma once

#include "StandardIncludes.h"

class Renderer : public Singleton<Renderer>
{
public:
	Renderer();
	virtual ~Renderer();

	ComPtr<ID3D12Device> GetDevice() const { return m_device; }

	void ConfigurePipeline(bool _useWarpDevice);

private:
	UINT EnableDebugLayer();
	void CreateDevice(bool _useWarpDevice);
	void GetHardwareAdapter(_In_ IDXGIFactory1* _factory,
							_Outptr_result_maybenull_ IDXGIAdapter1** _adapter,
							bool reqHighPerfAdapter = false);

	ComPtr<IDXGIFactory4> m_factory;
	ComPtr<ID3D12Device> m_device;
};

