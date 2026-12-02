#include "Texture.h"
#include "Renderer.h"
#include "DDSLoad.h"

Texture::Texture()
{
	m_texture = nullptr;
	m_ddsLoader = nullptr;
	m_index = -1;
	m_arraySize = 1;
}

Texture::~Texture()
{
	if (m_ddsLoader != nullptr)
	{
		delete m_ddsLoader;
		m_ddsLoader = nullptr;
	}
}

void Texture::Initialize(string _filename, Shader* _shader)
{
	if (_filename.size() > 0)
	{
		wstring wFilenamestr(_filename.begin(), _filename.end());
		LoadTextureFromFile(wFilenamestr);
	}
	
	CreateTexture(1);
	CreateShaderResourceView(_shader);
	UploadTexture();
}

void Texture::LoadTextureFromFile(wstring _filename)
{
	m_ddsLoader = new DDSLoad();
	m_ddsLoader->Load(_filename);
}

void Texture::CreateTexture(UINT16 _arraySize)
{
	m_arraySize = _arraySize;

	D3D12_RESOURCE_DESC textureDesc = {};
	D3D12_CLEAR_VALUE clearValue = {};
	D3D12_CLEAR_VALUE* pClearValue = nullptr;
	D3D12_RESOURCE_STATES initialState = D3D12_RESOURCE_STATE_COPY_DEST;
	textureDesc.MipLevels = 1;
	if (m_ddsLoader == nullptr)
	{
		WindowController& wc = WindowController::GetInstance();
		textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		textureDesc.Width = wc.GetWindowWidth();
		textureDesc.Height = wc.GetWindowHeight();
		textureDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;
	
		clearValue.Format = textureDesc.Format;
		float* bg = Renderer::GetInstance().GetBGColor();
		clearValue.Color[0] = bg[0];
		clearValue.Color[1] = bg[1];
		clearValue.Color[2] = bg[2];
		pClearValue = &clearValue;

		initialState = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
	}

	else
	{
		textureDesc.Format = m_ddsLoader->GetFomat();
		textureDesc.Width = m_ddsLoader->GetHeader()->width;
		textureDesc.Height = m_ddsLoader->GetHeader()->height;
		textureDesc.Flags = D3D12_RESOURCE_FLAG_NONE;
	}

	textureDesc.DepthOrArraySize = _arraySize;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.SampleDesc.Quality = 0;
	textureDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;

	auto heapProps = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
	auto device = Renderer::GetInstance().GetDevice().Get();
	M_ASSERT(SUCCEEDED(device->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &textureDesc,
		initialState, pClearValue, IID_PPV_ARGS(&m_texture))),
		"Failed to create committed texture resource");
}

void Texture::CreateShaderResourceView(Shader* _shader, D3D12_SRV_DIMENSION _dimension)
{
	auto r = &Renderer::GetInstance();
	auto device = r->GetDevice().Get();
	UINT descriptorSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
	UINT srvIndex = _shader->NextSRVIndex();
	CD3DX12_CPU_DESCRIPTOR_HANDLE srvHandle(_shader->GetDescrHeap()->GetCPUDescriptorHandleForHeapStart(), 
		srvIndex, descriptorSize);
	m_index = srvIndex - 1;

	D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
	if (m_ddsLoader != nullptr) { srvDesc.Format = m_ddsLoader->GetFomat(); }
	else srvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;

	srvDesc.ViewDimension = _dimension;
	srvDesc.Texture2D.MipLevels = 1;

	device->CreateShaderResourceView(m_texture.Get(), &srvDesc, srvHandle);
}

void Texture::UploadTexture()
{
	if (m_ddsLoader == nullptr) return;

	ComPtr<ID3D12Resource> textureUploadHeap;
	const UINT64 uploadBufferSize = GetRequiredIntermediateSize(m_texture.Get(), 0, m_arraySize);
	auto heapProps = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	auto resDescr = CD3DX12_RESOURCE_DESC::Buffer(uploadBufferSize);
	auto r = &Renderer::GetInstance();
	auto device = r->GetDevice().Get();
	auto res = device->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &resDescr,
		D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&textureUploadHeap));
	M_ASSERT(SUCCEEDED(res), "Failed to create texture upload heap.");

	UINT64 width = m_ddsLoader->GetHeader()->width;
	UINT64 height = m_ddsLoader->GetHeader()->height;

	std::vector<D3D12_SUBRESOURCE_DATA> textureData(m_arraySize);
	for (UINT i = 0; i < m_arraySize; ++i)
	{
		textureData[i].RowPitch = (width / 4) * 16;
		if (width == 512) { textureData[i].RowPitch = 1024; }
		//if (m_arraySize == 6)
		//{
		//	textureData[i].RowPitch = 2048;
		//}
		textureData[i].SlicePitch = textureData[i].RowPitch * (height / 4);
		textureData[i].pData = m_ddsLoader->GetData() + (i * textureData[i].SlicePitch);
	}

	auto c = r->GetCommands();
	c->Reset();
	UpdateSubresources(c->GetCommandList().Get(), m_texture.Get(), textureUploadHeap.Get(), 0, 0, m_arraySize, textureData.data());
	c->AddBarrier(m_texture.Get(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
	c->Close();
	c->Execute();
	r->WaitForPreviousFrame();
	r->WaitForPreviousFrame();
}

//std::vector<UINT8> Texture::GenerateTextureData()
//{
//	const UINT rowPitch = m_width * m_pixelSize;
//	const UINT cellPitch = rowPitch >> 3;
//	const UINT cellHeight = m_width >> 3;
//	const UINT textureSize = rowPitch * m_height;
//
//	std::vector<UINT8> data(textureSize);
//	UINT8* pData = &data[0];
//
//	for (UINT n = 0; n < textureSize; n += m_pixelSize)
//	{
//		UINT x = n % rowPitch;
//		UINT y = n / rowPitch;
//		UINT i = x / cellPitch;
//		UINT j = y / cellHeight;
//
//		if (i % 2 == j % 2)
//		{
//			pData[n] = 0x00;
//			pData[n + 1] = 0x00;
//			pData[n + 2] = 0x00;
//			pData[n + 3] = 0xff;
//		}
//
//		else
//		{
//			pData[n] = 0xff;
//			pData[n + 1] = 0xff;
//			pData[n + 2] = 0xff;
//			pData[n + 3] = 0xff;
//		}
//	}
//	return data;
//}