cbuffer SceneData : register(b0)
{
    float4x4 WVP;
};

struct PSInput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float4 yuv : YUV;
};


PSInput VSMain(float3 position : POSITION, float4 color : COLOR, float4 yuv : YUV)
{
    PSInput result;
    
    result.position = mul(float4(position, 1.0f), WVP);
    result.color = color;
    result.yuv = yuv;
    return result;
}

float4 PSMain(PSInput input) : SV_TARGET
{
    float a = (0.299 * input.color.x) + (0.587 * input.color.y) + (0.114 * input.color.z);
    float b = (-0.147 * input.color.x) + (-0.289 * input.color.y) + (0.436 * input.color.z);
    float c = (0.615 * input.color.x) + (-0.515 * input.color.y) + (-0.100 * input.color.z);
    a = a * input.yuv.x;
    b = b * input.yuv.y;
    c = c * input.yuv.z;
    float x = a + (1.140 * c);
    float y = a + (-0.395 * b) + (-0.581 * c);
    float z = a + (2.032 * b);
    input.color.x = x;
    input.color.y = y;
    input.color.z = z;
    if (input.yuv.w == 1)
    {
        input.color.x = 1 - input.color.x;
        input.color.y = 1 - input.color.y;
        input.color.z = 1 - input.color.z;
    }
    return input.color;

}