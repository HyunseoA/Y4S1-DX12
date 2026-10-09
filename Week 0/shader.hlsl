cbuffer SceneData : register(b0)
{
    float4x4 WVP;
};

struct PSInput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float3 yuv : YUV;
    bool inv : INV;
};


PSInput VSMain(float3 position : POSITION, float4 color : COLOR, float4 yuv : YUV)
{
    PSInput result;
    
    result.position = mul(float4(position, 1.0f), WVP);
    result.color = color;
    result.yuv = float3(yuv.x, yuv.y, yuv.z);
    result.inv = yuv.w;
    return result;
}

float4 PSMain(PSInput input) : SV_TARGET
{
    float r = input.yuv.x + (1.14 * input.yuv.z);
    float g = input.yuv.x - (0.395 * input.yuv.y) - (0.581 * input.yuv.z);
    float b = input.yuv.x + (2.032 * input.yuv.y);
    float4 yuvColor = (r, g, b, 1.0f);
    float4 resultColor = yuvColor;
    if (input.inv == 1)
    {
        resultColor.x = 1 - resultColor.x;
        resultColor.y = 1 - resultColor.y;
        resultColor.z = 1 - resultColor.z;
    }
    input.color = resultColor;
    return input.color;

}