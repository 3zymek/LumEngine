struct VertexInput {
    [vk_location(0)] float3 m_Position : POSITION;
    [vk_location(1)] float3 m_Normal : NORMAL;
    [vk_location(2)] float2 m_UV : TEXCOORD0;
};

struct VertexOutput {
    float4 m_Position : SV_Position;
    [vk_location(1)] float2 m_UV : TEXCOORD1;
};

[shader("vertex")]
VertexOutput VertexMain(VertexInput input) {
    VertexOutput out;
    out.m_Position = float4( input.m_Position, 1.0 );
    out.m_UV = input.m_UV;
    return out;
}





[vk_binding(0, 0)] Texture2D in_FrameTexture : register(t0, space0);
[vk_binding(1, 0)] SamplerState in_Sampler : register(s0, space0);

struct FragmentInput {
    [vk_location(1)] float2 m_UV : TEXCOORD1;
};

struct FragmentOutput {
    float4 m_Color : SV_Target0;
};

[shader("pixel")]
FragmentOutput FragmentMain(FragmentInput input) {
    FragmentOutput out;
    out.m_Color = float4(in_FrameTexture.Sample(in_Sampler, input.m_UV).rgb, 1.0);
    return out;
}