struct VertexInput
{
    uint sv_VertexIndex : SV_VertexID;
};
struct VertexOutput
{
    float4 sv_Position : SV_Position;
    [vk_location(0)]
    float2 m_UV : TEXCOORD0;
};

[shader("vertex")]
VertexOutput VertexMain(VertexInput input)
{
    const Array<float2, 3> positions = Array<float2, 3>(
        float2(-1.0, -1.0),
        float2(3.0, -1.0),
        float2(-1.0, 3.0));

    float2 position = positions[input.sv_VertexIndex];
    VertexOutput out;
    out.sv_Position = float4(position, 0.0, 1.0);
    out.m_UV = position * 0.5 + 0.5;
    return out;
}

[vk_binding(0, 0)]
Texture2D u_Albedo;

[vk_binding(1, 0)]
Texture2D u_Depth;

[vk_binding(2, 0)]
Texture2D u_Normal;

[vk_binding(3, 0)]
SamplerState u_Sampler;

struct DirectionalLight
{
    float4 m_Direction;
    float4 m_Color;
    float m_Intensity;
};
[vk_binding(4, 0)]
ConstantBuffer<DirectionalLight> u_DirectionalLight : register(b3, space0);

struct CameraData
{
    float4x4 m_View;
    float4x4 m_Projection;
    float4x4 m_InvertedProjection;
    float4 m_Position;
};
[vk_binding(5, 0)]
ConstantBuffer<CameraData> u_CameraData;

struct FragmentInput
{
    [vk_location(0)]
    float2 m_UV : TEXCOORD0;
};

struct FragmentOutput
{
    float4 sv_Color : SV_Target0;
};

[shader("fragment")]
FragmentOutput FragmentMain(FragmentInput input)
{
    float3 albedo = u_Albedo.Sample(u_Sampler, input.m_UV).rgb;
    float depth = u_Depth.Sample(u_Sampler, input.m_UV).r;

    float4 ndc = float4(
        input.m_UV * 2.0 - 1.0,
        depth * 2.0 - 1.0,
        1);

    float4 viewPos = mul(u_CameraData.m_InvertedProjection, ndc);
    viewPos /= viewPos.w;
    float3 fragPos = viewPos.xyz;

    float3 normal = u_Normal.Sample(u_Sampler, input.m_UV).xyz;
    normal = normalize(normal);

    float3 lightDir = normalize(-u_DirectionalLight.m_Direction.xyz);
    float diffuse = max(dot(normal, lightDir), 0.0);
    float3 lo = albedo * u_DirectionalLight.m_Color.rgb * u_DirectionalLight.m_Intensity * diffuse;

    FragmentOutput out;
    out.sv_Color = float4(lo, 1.0);
    return out;
}
