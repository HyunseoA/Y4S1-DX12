#include "Camera.h"

Camera* Camera::s_current;

Camera::Camera()
{
	m_projection = {};
	m_view = {};
	m_position = {};
	m_lookAt = {};
	m_rotation = {};
	m_angle = 0;
}

Camera::~Camera()
{
}

Camera::Camera(int _width, int _height)
{
	m_position = {};
	m_lookAt = {};
	m_rotation = {};
	m_angle = 0;

	XMMATRIX projection = XMMatrixPerspectiveFovLH(XMConvertToRadians(45.0f),
		(float)_width / (float)_height, 0.1f, 100.0f);
	XMStoreFloat4x4(&m_projection, projection);
	// Ortho
	// m_projection = XMMatrixOrthographicLH(_width, _height, 0.1f, 100f);

	m_position = { 0.0f, 1.0f, -3.0f };
	m_lookAt = { 0.0f, 0.0f, 0.0f };
	XMVECTOR camUp = { 0.0f, 1.0f, 0.0f };
	XMMATRIX view = XMMatrixLookAtLH(XMLoadFloat3(&m_position), XMLoadFloat3(&m_lookAt), camUp);
	XMStoreFloat4x4(&m_view, view);
}

void Camera::Rotate()
{
	m_angle += 0.1f;
	m_lookAt.x = cos(DirectX::XMConvertToRadians(m_angle)) * 100;
	m_lookAt.z = sin(DirectX::XMConvertToRadians(m_angle)) * 100;

	XMVECTOR camUp = { 0.0f, 1.0f, 0.0f };
	XMMATRIX view = XMMatrixLookAtLH(XMLoadFloat3(&m_position), XMLoadFloat3(&m_lookAt), camUp);
	XMStoreFloat4x4(&m_view, view);
}
