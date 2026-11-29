#pragma once

#include "StandardIncludes.h"
using Microsoft::WRL::ComPtr;

class Texture;
struct Vertex;

class Mesh : public IRenderable
{
public:
	Mesh();
	virtual ~Mesh();

	void Initialize(string _filename, Shader* _shader);
	virtual void Render(XMMATRIX _viewProj);

	
private:
	void CalculateTangents(vector<Vertex*> _vertices, XMFLOAT3& _tangent, XMFLOAT3& _bitangent);
	void CreateVertexBuffer(string _filename);
	void CreateIndexBuffer();

	ComPtr<ID3D12Resource> m_vertexBuffer;
	D3D12_VERTEX_BUFFER_VIEW m_vertexBufferView;

	UINT m_indexBufferSize;
	ComPtr<ID3D12Resource> m_indexBuffer;
	D3D12_INDEX_BUFFER_VIEW m_indexBufferView;
};