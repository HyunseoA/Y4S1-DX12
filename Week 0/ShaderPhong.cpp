#include "ShaderPhong.h"
#include "Renderer.h"

ShaderPhong::ShaderPhong()
{
	SetShaderFile(L"phong.hlsl");
}

void ShaderPhong::CreatePipelineState()
{
	VTX_PosNormTexTanBit* vtx = new VTX_PosNormTexTanBit();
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

void ShaderPhong::SetPipelineState(IRenderable* _renderable, PipelineStateDefs _def)
{
	Shader::SetPipelineState(_renderable );

	auto r = &Renderer::GetInstance();
	auto c = r->GetCommands()->GetCommandList().Get();
	auto cbData = reinterpret_cast<CB_Phong*>(ConstantBufferAddress());
	FXMVECTOR lightPos = FXMVECTOR{ 0.0f, 0.5f, -2.5f};

	DirectX::XMStoreFloat4(&cbData->material.DiffuseColor, FXMVECTOR{ 1.0f, 1.0f, 1.0f, 1.0f });
	DirectX::XMStoreFloat(&cbData->material.SpecularStrength, FXMVECTOR{ 4.0f });
	DirectX::XMStoreFloat4(&cbData->material.SpecularColor, FXMVECTOR{ 1.0f, 1.0f, 1.0f, 1.0f });
	
	cbData->material.TexIndDiffuse = _renderable->GetTexDiffuse()->GetIndex();
	if (_renderable->GetTexSpecular() == nullptr) cbData->material.TexIndSpecular = -1;
	else cbData->material.TexIndSpecular = _renderable->GetTexSpecular()->GetIndex();
	if (_renderable->GetTexNormal() == nullptr) cbData->material.TexIndNormal = -1;
	else cbData->material.TexIndNormal = _renderable->GetTexNormal()->GetIndex();
	for (UINT count = 0; count < 1; count++)
	{
		FXMVECTOR origin = { -0.8f + (0.5f * count), 0, 0 };

		DirectX::XMStoreFloat4(&cbData->lights[count].AmbientColor, FXMVECTOR{0.2f, 0.2f, 0.2f, 1.0f});
		DirectX::XMStoreFloat3(&cbData->lights[count].Position, lightPos);
		DirectX::XMStoreFloat4(&cbData->lights[count].Color, FXMVECTOR{ 1.0f , 1.0f, 1.0f, 1.0f});
		DirectX::XMStoreFloat3(&cbData->lights[count].ConstLinQuad, FXMVECTOR{ 1.0f, 0.02f, 0.005f });
		DirectX::XMStoreFloat3(&cbData->lights[count].SpotDirection, origin - lightPos);
		DirectX::XMStoreFloat2(&cbData->lights[count].SpotConeFalloff, FXMVECTOR{ XMConvertToRadians(10), 100.0f });
	}
	cbData->LightCount = 1;
	cbData->IstancingEnabled = _renderable->IsInstanced();
	DirectX::XMStoreFloat4(&cbData->CameraPosition, Camera::Current()->GetPosition());

}