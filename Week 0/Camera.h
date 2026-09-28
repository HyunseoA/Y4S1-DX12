#pragma once

#include "StandardIncludes.h"

class Camera
{
public:
	Camera();
	Camera(int _width, int _height);
	virtual ~Camera();

	XMMATRIX GetViewProjection() const
	{
		return XMLoadFloat4x4(&m_view) * XMLoadFloat4x4(&m_projection);
	}

private:
	XMFLOAT4X4 m_projection;
	XMFLOAT4X4 m_view;
};

