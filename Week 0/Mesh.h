#pragma once

#include "StandardIncludes.h"
using Microsoft::WRL::ComPtr;

class Mesh : public IRenderable
{
public:
	Mesh();
	virtual ~Mesh() {}

	void Initialize(ID3D12Device* _device, Shader* _shader);
	virtual void Render(ID3D12GraphicsCommandList* _commandList, XMMATRIX _viewProj);
	void refresh(ID3D12Device* _device);

	bool* getINV() { return &inv; }
	void setY(float x) { y = x; }
	void setU(float x) { u = x; }
	void setV(float x) { v = x; }
	void setInv(bool x) { inv = x; }

private:
	void CreateVertexBuffer(ID3D12Device* _device);
	void CreateIndexBuffer(ID3D12Device* _device);

	ComPtr<ID3D12Resource> m_vertexBuffer;
	D3D12_VERTEX_BUFFER_VIEW m_vertexBufferView;

	UINT m_indexBufferSize;
	ComPtr<ID3D12Resource> m_indexBuffer;
	D3D12_INDEX_BUFFER_VIEW m_indexBufferView;
	bool inv;
	float y; float u; float v;
};