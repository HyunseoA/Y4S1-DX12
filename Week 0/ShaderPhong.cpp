#include "ShaderPhong.h"
#include "Renderer.h"

ShaderPhong::ShaderPhong()
{
	SetShaderFile(L"phong.hlsl");
	m_lightPos = XMFLOAT4{ 0.5f, 0.5f, -2.0f, 0.0f };
	m_specStr = 4.0f;
	m_sColor = { 1.0f, 1.0f, 1.0f, 0.0f };
	m_diffuseColor = { 1.0f, 1.0f, 1.0f, 1.0f };
}

void ShaderPhong::CreatePipelineState()
{
	VTX_PosNormTex* vtx = new VTX_PosNormTex();
	SetVertexType(vtx);
	SetInputElementDescs(vtx->InputElementDescs);
	SetInputElemDescSize(_countof(vtx->InputElementDescs));
	SetConstantBufferSize(sizeof(CB_Phong));
	Shader::CreatePipelineState();
}

void ShaderPhong::CreateConstantBuffer(UINT64 _bufferSize)
{
	Shader::CreateConstantBuffer(sizeof(CB_Phong));
}

void ShaderPhong::SetPipelineState()
{
	Shader::SetPipelineState();
	auto r = &Renderer::GetInstance();
	auto c = r->GetCommands()->GetCommandList().Get();
	CB_Phong* cbData = reinterpret_cast<CB_Phong*>(&GetConstantData()[r->GetFrameIndex()]);
	DirectX::XMStoreFloat4(&cbData->DiffuseColor, FXMVECTOR{ m_diffuseColor.x, m_diffuseColor.y, m_diffuseColor.z, m_diffuseColor.w });
	DirectX::XMStoreFloat4(&cbData->AmbientLight, FXMVECTOR{ 0.2f, 0.2f, 0.2f, 1.0f });
	DirectX::XMStoreFloat3(&cbData->LightPosition, FXMVECTOR{ m_lightPos.x, m_lightPos.y, m_lightPos.z, m_lightPos.w});
	DirectX::XMStoreFloat4(&cbData->LightColor, FXMVECTOR{ 1.0f, 1.0f, 1.0f, 1.0f });
	DirectX::XMStoreFloat(&cbData->SpecularStrength, FXMVECTOR{ m_specStr });
	DirectX::XMStoreFloat4(&cbData->SpecularColor, FXMVECTOR{ m_sColor.x, m_sColor.y, m_sColor.z, m_sColor.w });
	DirectX::XMStoreFloat4(&cbData->CameraPosition, FXMVECTOR{ 0.0f, 1.0f, -3.0f });

}

void ShaderPhong::SetVariables(XMFLOAT4 _LightPos, float _SpecStr, XMFLOAT4 _SpecColor)
{
	m_lightPos = _LightPos;
	m_specStr = _SpecStr;
	m_sColor = _SpecColor;
}

void ShaderPhong::SetColor(XMFLOAT4 _color)
{
	m_diffuseColor = _color;
}