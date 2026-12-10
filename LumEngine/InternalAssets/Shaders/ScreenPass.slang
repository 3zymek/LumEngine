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

struct VertexInput
{

    [vk_location(LUMSL_POSITION)]
    float3 m_Position : POSITION;

    [vk_location(LUMSL_NORMAL)]
    float3 m_Normal : NORMAL;

    [vk_location(LUMSL_TEXCOORD)]
    float2 m_UV : TEXCOORD0;
};

struct VertexOutput
{
    float4 m_Position : SV_Position;

    [vk_location(LUMSL_TEXCOORD)]
    float2 m_UV : TEXCOORD1;
};

[shader("vertex")]
VertexOutput VertexMain(VertexInput input)
{
    VertexOutput out;
    out.m_Position = float4(input.m_Position, 1.0);
    out.m_UV = input.m_UV;
    return out;
}

[vk_binding(LUMSB_SCREEN_IMAGE, 0)]
Texture2D in_FrameTexture : register(t0, space0);
[vk_binding(LUMSB_SCREEN_SAMPLER, 0)]
SamplerState in_Sampler : register(s0, space0);

struct FragmentInput
{
    [vk_location(LUMSL_TEXCOORD)]
    float2 m_UV : TEXCOORD1;
};

struct FragmentOutput
{
    float4 m_Color : SV_Target0;
};

[shader("pixel")]
FragmentOutput FragmentMain(FragmentInput input)
{
    FragmentOutput out;
    out.m_Color = float4(in_FrameTexture.Sample(in_Sampler, input.m_UV).rgb, 1.0);
    return out;
}
