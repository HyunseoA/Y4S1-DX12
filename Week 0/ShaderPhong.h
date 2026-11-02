#pragma once

#include "Shader.h"

class ShaderPhong : public Shader
{
public:
	ShaderPhong();

	struct CB_Phong : ConstantBuffer
	{
		XMFLOAT4 DiffuseColor;
		XMFLOAT4 AmbientLight;
		XMFLOAT3 LightPosition;
		float pad0;
		XMFLOAT4 LightColor;
		float SpecularStrength;
		XMFLOAT3 pad1;
		XMFLOAT4 SpecularColor;
		XMFLOAT4 CameraPosition;
	};

	virtual void SetPipelineState() override;
	void SetVariables(XMFLOAT4 _LightPos, float _SpecStr, XMFLOAT4 _SpecColor);
	void SetColor(XMFLOAT4 _color);
protected:
	
	virtual void CreatePipelineState() override;
	virtual void CreateConstantBuffer(UINT64 _bufferSize) override;

private:
	XMFLOAT4 m_lightPos;
	float m_specStr;
	XMFLOAT4 m_sColor;
	XMFLOAT4 m_diffuseColor;
};

