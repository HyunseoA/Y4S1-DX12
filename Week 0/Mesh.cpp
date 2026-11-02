#include "Mesh.h"

Mesh::Mesh()
{
	m_vertexBuffer = nullptr;
	m_vertexBufferView = {};
	m_indexBufferSize = 0;
	m_indexBuffer = nullptr;
	m_indexBufferView = {};
	inv = false;
	y, u, v = 0;
}

void Mesh::Initialize(ID3D12Device* _device, Shader* _shader)
{
	SetShader(_shader);
	CreateVertexBuffer(_device);
	CreateIndexBuffer(_device);
}

void Mesh::CreateVertexBuffer(ID3D12Device* _device)
{
	Vertex triangleVertices[] =
	{
		{{0.0f,0.0f,0.0f}, {1,0,0,1.0f}, {y,u,v,(float)inv}},
		{{-0.50f,0.0f,0.0f}, {0.0f,1.0f,0.0f,1.0f}, {y,u,v,(float)inv}},
		{{-0.25f, 0.5f,0.0f}, {0.0f,0.0f,1.0f,1.0f}, {y,u,v,(float)inv}},
		{{0.25f,0.5f,0.0f}, {1.0f,1.0f,1.0f,1.0f}, {y,u,v,(float)inv}},
		{{0.5f, 0.0f, 0.0f} , {1.0f, 1.0f, 0.0f, 1.0f}, {y,u,v,(float)inv}},
		{{0.25f, -0.5f, 0.0f}, {0.294f, 0.0f, 0.51f, 1.0f}, {y,u,v,(float)inv}},
		{{-0.25f, -0.5f, 0.0f}, {0.502f,0.0f,0.502f,1.0f}, {y,u,v,(float)inv}}
	};
	auto heapPropertices = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	auto resourceDescr = CD3DX12_RESOURCE_DESC::Buffer(sizeof(triangleVertices));
	M_ASSERT(SUCCEEDED(_device->CreateCommittedResource(&heapPropertices, D3D12_HEAP_FLAG_NONE, &resourceDescr,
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

void Mesh::Render(ID3D12GraphicsCommandList* _commandList, XMMATRIX _viewProj)
{
	ConstantBuffer* cbData = &GetShader()->GetConstantData()[Renderer::GetInstance().GetFrameIndex()];
	XMStoreFloat4x4(&cbData->WVP, XMMatrixTranspose(_viewProj));
	//cout << yuv[0] << ", " << yuv[1] << ", " << yuv[2] << endl;
	
	


	//cout << save << endl;
	_commandList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	_commandList->IASetVertexBuffers(0, 1, &m_vertexBufferView);
	_commandList->IASetIndexBuffer(&m_indexBufferView);
	//_commandList->DrawInstanced(3, 1, 0, 0);
	_commandList->DrawIndexedInstanced(m_indexBufferSize, 1, 0, 0, 0);
}

void Mesh::CreateIndexBuffer(ID3D12Device* _device)
{
	unsigned short iList[] = {
		0,1,2, 0,2,3, 0,3,4, 0,4,5, 0,5,6, 0,6,1
	};

	m_indexBufferSize = sizeof(iList);

	auto hProp = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	auto rDesc = CD3DX12_RESOURCE_DESC::Buffer(m_indexBufferSize);
	M_ASSERT(SUCCEEDED(_device->CreateCommittedResource(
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

void Mesh::refresh(ID3D12Device* _device) // update triangle vertices each render so the yuv changes can be reflected.
{
	
	Vertex triangleVertices[] =
	{
		{{0.0f,0.0f,0.0f}, {1,0,0,1.0f}, {y,u,v,(float)inv}},
		{{-0.50f,0.0f,0.0f}, {0.0f,1.0f,0.0f,1.0f}, {y,u,v,(float)inv}},
		{{-0.25f, 0.5f,0.0f}, {0.0f,0.0f,1.0f,1.0f}, {y,u,v,(float)inv}},
		{{0.25f,0.5f,0.0f}, {1.0f,1.0f,1.0f,1.0f}, {y,u,v,(float)inv}},
		{{0.5f, 0.0f, 0.0f} , {1.0f, 1.0f, 0.0f, 1.0f}, {y,u,v,(float)inv}},
		{{0.25f, -0.5f, 0.0f}, {0.294f, 0.0f, 0.51f, 1.0f}, {y,u,v,(float)inv}},
		{{-0.25f, -0.5f, 0.0f}, {0.502f,0.0f,0.502f,1.0f}, {y,u,v,(float)inv}}
	};
	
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