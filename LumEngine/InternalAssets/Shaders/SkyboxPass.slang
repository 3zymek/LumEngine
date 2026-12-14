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
    [vk_location(0)]
    float3 m_Direction;
};

[vk_binding(LUMSB_CAMERA_DATA, 0)]
ConstantBuffer<CameraData> u_CameraData;

[vk_binding(LUMSB_SKYBOX_ARRAY, 0)]
TextureCube<float4> u_EnvironmentMap;

[vk_binding(LUMSB_SKYBOX_SAMPLER, 0)]
SamplerState u_EnvironmentSampler;

[shader("vertex")]
VertexOutput VSMain(VertexInput inp)
{
    VertexOutput output;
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
    output.sv_Color = u_EnvironmentMap.Sample(
        u_EnvironmentSampler,
        normalize(inp.m_Direction));
    return output;
}
