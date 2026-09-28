#pragma once

#include "StandardIncludes.h"

class Unit : public Mesh
{
public:
	Unit();
	virtual ~Unit();

	XMFLOAT3 GetPosition() const { return m_position; }
	XMFLOAT3 GetRotation() const { return m_rotation; }
	XMFLOAT3 GetScale() const { return m_scale; }

	void SetPosition(XMFLOAT3 _value) { m_position = _value; }
	void SetRotation(XMFLOAT3 _value) { m_rotation = _value; }
	void SetScale(XMFLOAT3 _value) { m_scale = _value; }

	void Render(ID3D12GraphicsCommandList* _commandList, XMMATRIX _viewProj) override;
private:
	XMFLOAT3 m_position;
	XMFLOAT3 m_rotation;
	XMFLOAT3 m_scale;
};

