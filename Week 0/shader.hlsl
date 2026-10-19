cbuffer SceneData : register(b0)
{
    float4x4 WVP;
};

struct PSInput
{
    float4 position : SV_POSITION;
    float4 color : COLOR0;
    float2 uv : TEXCOORD0;
};

struct VSInput
{
    float3 position : POSITION;
    float4 color : COLOR0;
    float2 uv : TEXCOORD0;
};
Texture2D g_texture : register(t0);
SamplerState g_samepler : register(s0);

PSInput VSMain(VSInput _input)
{
    PSInput result;
    
    result.position = mul(float4(_input.position, 1.0f), WVP);
    result.color = _input.color;
    result.uv = _input.uv;
    
    return result;
}

float4 PSMain(PSInput input) : SV_TARGET
{
    return g_texture.Sample(g_samepler, input.uv) * input.color;
}