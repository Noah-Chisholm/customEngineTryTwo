struct VSInput {
    float3 location : POSITION;
    float4 color : COLOR;
};

struct VSOutput
{
    float4 location : SV_POSITION;
    float4 color : COLOR;
};

VSOutput VSMain(VSInput input)
{
    VSOutput output;

    output.location = float4(input.location, 1.0f);
    output.color = input.color;

    return output;
}

float4 PSMain(VSOutput input) : SV_TARGET
{
    return input.color;
}