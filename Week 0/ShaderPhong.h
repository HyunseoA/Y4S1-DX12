#pragma once

#include "Shader.h"

class ShaderPhong : public Shader
{
public:
	ShaderPhong();

	struct CB_Phong : ConstantBuffer
	{
		XMFLOAT4 DiffuseColor;
	};

	virtual void SetPipelineState() override;

protected:
	
	virtual void CreatePipelineState() override;
	virtual void CreateConstantBuffer(UINT64 _bufferSize) override;
};

