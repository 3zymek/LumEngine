/*******************************************************/
/* /                                                 \ */
/*|-------------------|LumEngine|---------------------|*/
/*|            Cross-Platform Game Engine             |*/
/*|===================================================|*/
/*|                    GitHub:                        |*/
/*|       https://github.com/3zymek/LumEngine         |*/
/*|                                                   |*/
/*|        Copyright (c) 2025-present 3zymek          |*/
/*|          Licensed under the MIT License           |*/
/* \                                                 / */
/*******************************************************/
#include "Modules/Rendering/ShaderMacros.hpp"

float3 Fresnel(float cosTheta, float3 f0)
{
    return f0 + (1.0 - f0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

float GGX(float3 n, float3 h, float roughness)
{
    float a = max(roughness * roughness, 0.001);
    float a2 = a * a;
    float nDotH = max(dot(n, h), 0.0);
    float nDotH2 = nDotH * nDotH;

    float denom = (nDotH2 * (a2 - 1.0) + 1.0);
    denom = LUMS_PI * denom * denom;

    return a2 / denom;
}
float SchlickGGX(float nDotV, float roughness)
{
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;
    return nDotV / (nDotV * (1.0 - k) + k);
}
float GeometrySmith(float3 n, float3 v, float3 l, float roughness)
{
    float nDotV = max(dot(n, v), 0.0);
    float nDotL = max(dot(n, l), 0.0);
    float ggx1 = SchlickGGX(nDotV, roughness);
    float ggx2 = SchlickGGX(nDotL, roughness);
    return ggx1 * ggx2;
}
float3 CookTorrance(float3 n, float3 v, float3 l, float roughness, float3 f0)
{
    float3 h = normalize(v + l);

    float d = GGX(n, h, roughness);
    float g = GeometrySmith(n, v, l, roughness);
    float3 f = Fresnel(max(dot(h, v), 0.0), f0);

    float3 numerator = d * g * f;
    float denom = 4.0 * max(dot(n, v), 0.0) * max(dot(n, l), 0.0) + 0.0001;
    return numerator / denom;
}

struct LightingContext
{
    float3 m_Albedo = float3(0.0);
    float3 m_N = float3(0.0);
    float3 m_V = float3(0.0);
    float3 m_F0 = float3(0.0);
    float m_Roughness = 0.0;
    float m_Metalness = 0.0;
    float3 m_FragPos = float3(0.0);
};
void CalculateDirectionalLight(inout float3 result, LightingContext ctx)
{
    float shadow = 0.01;
    float3 l = normalize(-u_DirectionalLight.m_Direction.xyz);

    float3 h = normalize(ctx.m_V + l);
    float nDotL = max(dot(ctx.m_N, l), 0.0);
    float3 F = Fresnel(max(dot(h, ctx.m_V), 0.0), ctx.m_F0);
    float3 kS = F;
    float3 kD = (1.0 - kS) * (1.0 - ctx.m_Metalness);
    float3 specular = CookTorrance(ctx.m_N, ctx.m_V, l, ctx.m_Roughness, ctx.m_F0);

    float3 diffuse = (ctx.m_Albedo / LUMS_PI) * kD;
    result += (1.0 - shadow) * (diffuse + specular) * nDotL * u_DirectionalLight.m_Color.rgb * u_DirectionalLight.m_Intensity;
}

// Vertex shader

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

// Fragment shader

[vk_binding(LUMSB_LIGHT_ALBEDO, 0)]
Texture2D u_Albedo;

[vk_binding(LUMSB_LIGHT_DEPTH, 0)]
Texture2D u_Depth;

[vk_binding(LUMSB_LIGHT_NORMAL, 0)]
Texture2D u_Normal;

[vk_binding(LUMSB_LIGHT_SAMPLER, 0)]
SamplerState u_Sampler;

struct DirectionalLight
{
    float4 m_Direction;
    float4 m_Color;
    float m_Intensity;
};
[vk_binding(LUMSB_LIGHT_DIRECTIONAL, 0)]
ConstantBuffer<DirectionalLight> u_DirectionalLight : register(b3, space0);

struct CameraData
{
    float4x4 m_View;
    float4x4 m_Projection;
    float4x4 m_InvertedProjection;
    float4 m_Position;
};
[vk_binding(LUMSB_CAMERA_DATA, 0)]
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
    float4 albedo = u_Albedo.Sample(u_Sampler, input.m_UV);
    float roughness = albedo.a;

    float4 normal = u_Normal.Sample(u_Sampler, input.m_UV);
    float metalness = normal.a;
    float3 normalMap = normal.rgb;

    float depth = u_Depth.Sample(u_Sampler, input.m_UV).r;

    float4 ndc = float4(
        input.m_UV * 2.0 - 1.0,
        depth,
        1.0);

    float4 viewPos = mul(u_CameraData.m_InvertedProjection, ndc);
    viewPos /= viewPos.w;
    float3 fragPos = viewPos.xyz;

    float3 v = normalize(u_CameraData.m_Position.xyz - fragPos);
    float3 n = normalize(normalMap);

    float3 f0 = lerp(float3(0.04), albedo.rgb, metalness);

    float3 lo = float3(0.0);

    LightingContext ctx;
    ctx.m_Albedo = albedo.rgb;
    ctx.m_F0 = f0;
    ctx.m_FragPos = fragPos;
    ctx.m_Metalness = metalness;
    ctx.m_N = n;
    ctx.m_V = v;
    ctx.m_Roughness = roughness;
    CalculateDirectionalLight(lo, ctx);

    FragmentOutput shaderOut;
    shaderOut.sv_Color = float4(lo.rgb, 1.0);
    return shaderOut;
}
