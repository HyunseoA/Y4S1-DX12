#include "Mesh.h"
#include "Renderer.h"

Mesh::Mesh()
{
	m_vertexBuffer = nullptr;
	m_vertexBufferView = {};
	m_indexBufferSize = 0;
	m_indexBuffer = nullptr;
	m_indexBufferView = {};
}

Mesh::~Mesh()
{
	Texture* t0 = GetTexture0();
	if (t0 != nullptr)
	{
		delete t0;
		SetTexture0(nullptr);
	}
	Texture* t1 = GetTexture1();
	if (t1 != nullptr)
	{
		delete t1;
		SetTexture1(nullptr);
	}
}
void Mesh::Initialize(Shader* _shader)
{
	SetShader(_shader);
	CreateVertexBuffer();
	CreateIndexBuffer();
	
	Texture* t0 = new Texture();
	t0->Initialize(L"..\\Assets\\Textures\\Wood.dds", _shader);
	SetTexture0(t0);

	Texture* t1 = new Texture();
	t1->Initialize(L"..\\Assets\\Textures\\Emoji.dds", _shader);
	SetTexture1(t1);
}

void Mesh::CreateVertexBuffer()
{
	Vertex triangleVertices[] =
	{
		{{-0.25f,  0.25f, 0.0f}, {1.0f,0.0f,0.0f,1.0f}, {0.0f,0.0f}},
		{{ 0.25f, -0.25f, 0.0f}, {0.0f,1.0f,0.0f,1.0f}, {1.0f,1.0f}},
		{{-0.25f, -0.25f, 0.0f}, {0.0f,0.0f,1.0f,1.0f}, {0.0f,1.0f}},
		{{ 0.25f,  0.25f, 0.0f}, {1.0f,0.0f,0.0f,1.0f}, {1.0f,0.0f}}
	};

	auto heapPropertices = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	auto resourceDescr = CD3DX12_RESOURCE_DESC::Buffer(sizeof(triangleVertices));
	auto device = Renderer::GetInstance().GetDevice().Get();
	M_ASSERT(SUCCEEDED(device->CreateCommittedResource(&heapPropertices, D3D12_HEAP_FLAG_NONE, &resourceDescr,
		D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
		IID_PPV_ARGS(&m_vertexBuffer))),
		"Failed to create commit resource");

	UINT8* pVertexDataBegin;
	CD3DX12_RANGE readRange(0, 0);
	M_ASSERT(SUCCEEDED(m_vertexBuffer->Map(0, &readRange, reinterpret_cast<void**>(&pVertexDataBegin))),
		"Failed to map vertex buffer");
	memcpy(pVertexDataBegin, triangleVertices, sizeof(triangleVertices));
	m_vertexBuffer->Unmap(0, nullptr);

	m_vertexBufferView.BufferLocation = m_vertexBuffer->GetGPUVirtualAddress();
	m_vertexBufferView.StrideInBytes = sizeof(Vertex);
	m_vertexBufferView.SizeInBytes = sizeof(triangleVertices);
}

void Mesh::CreateIndexBuffer()
{
	unsigned short iList[] = {
		0,1,2, 0,1,3
	};

	m_indexBufferSize = sizeof(iList);

	auto hProp = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	auto rDesc = CD3DX12_RESOURCE_DESC::Buffer(m_indexBufferSize);
	auto device = Renderer::GetInstance().GetDevice().Get();
	M_ASSERT(SUCCEEDED(device->CreateCommittedResource(
		&hProp, D3D12_HEAP_FLAG_NONE, &rDesc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&m_indexBuffer))),
		"Failed to map index buffer upload heap");

	UINT8* pIndexDataBegin;
	CD3DX12_RANGE readRange(0, 0);
	M_ASSERT(SUCCEEDED(m_indexBuffer->Map(0, &readRange, reinterpret_cast<void**>(&pIndexDataBegin))), "Failed to map index buffer upload heap");
	memcpy(pIndexDataBegin, iList, m_indexBufferSize);
	m_indexBuffer->Unmap(0, nullptr);
	
	m_indexBufferView.BufferLocation = m_indexBuffer->GetGPUVirtualAddress();
	m_indexBufferView.SizeInBytes = m_indexBufferSize;
	m_indexBufferView.Format = DXGI_FORMAT_R16_UINT;
}

void Mesh::Render(XMMATRIX _viewProj)
{
	GetShader()->SetPipelineState();

	auto r = &Renderer::GetInstance();
	auto c = r->GetCommands()->GetCommandList().Get();
	ConstantBuffer* cbData = &GetShader()->GetConstantData()[r->GetFrameIndex()];
	XMStoreFloat4x4(&cbData->WVP, XMMatrixTranspose(_viewProj));

	c->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	c->IASetVertexBuffers(0, 1, &m_vertexBufferView);
	c->IASetIndexBuffer(&m_indexBufferView);
	c->DrawIndexedInstanced(m_indexBufferSize / sizeof(unsigned short), 1, 0, 0, 0);
}