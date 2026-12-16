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
#include "ShaderTypes.slang"

struct VertexInput
{
    [vk_location(LUMSL_POSITION)]
    float3 m_Position : POSITION;
};

struct VertexOutput
{
    float4 sv_Position : SV_Position;

    [vk_location(0)]
    float3 m_Direction;
};

[vk_binding(LUMSB_CAMERA_DATA, 0)]
ConstantBuffer<CameraData> u_CameraData;

[vk_binding(LUMSB_SKYBOX_ARRAY, 1)]
TextureCube<float4> u_EnvironmentMap;

[vk_binding(LUMSB_SKYBOX_SAMPLER, 1)]
SamplerState u_EnvironmentSampler;

[shader("vertex")]
VertexOutput VSMain(VertexInput inp)
{
    VertexOutput output;
    
    // Calculate world space -> view space -> clip space
    float3x3 viewRot = (float3x3)u_CameraData.m_View;
    float4 viewPos = float4(mul(viewRot, inp.m_Position), 1.0);
    float4 clipSpaced = mul(u_CameraData.m_Projection, viewPos);

    // Forced z = z / w (w / w = 1) for skybox to be the furthest fragment
    output.sv_Position = float4(clipSpaced.xy, clipSpaced.w, clipSpaced.w);

    // Direction is position of vertex because camera is in view space an cubemap vertices are [0 - 1]
    output.m_Direction = inp.m_Position;
    return output;
    
}

struct FragmentInput
{
    [vk_location(0)]
    float3 m_Direction;
};

struct FragmentOutput
{
    [vk_location(0)]
    float4 sv_Color : SV_Target;
};

[shader("fragment")]
FragmentOutput FSMain(FragmentInput inp)
{
    FragmentOutput output;
    output.sv_Color = u_EnvironmentMap.Sample( u_EnvironmentSampler, normalize(inp.m_Direction));
    return output;
}
