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

float3x3 inverse(float3x3 m)
{
    float a00 = m[0][0], a01 = m[0][1], a02 = m[0][2];
    float a10 = m[1][0], a11 = m[1][1], a12 = m[1][2];
    float a20 = m[2][0], a21 = m[2][1], a22 = m[2][2];

    float b01 = a22 * a11 - a12 * a21;
    float b11 = -a22 * a10 + a12 * a20;
    float b21 = a21 * a10 - a11 * a20;

    float det = a00 * b01 + a01 * b11 + a02 * b21;
    float invDet = 1.0 / det;

    return float3x3(
        b01 * invDet, (-a22 * a01 + a02 * a21) * invDet, (a12 * a01 - a02 * a11) * invDet,
        b11 * invDet, (a22 * a00 - a02 * a20) * invDet, (-a12 * a00 + a02 * a10) * invDet,
        b21 * invDet, (-a21 * a00 + a01 * a20) * invDet, (a11 * a00 - a01 * a10) * invDet);
}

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
    float4 sv_Position : SV_Position;

    [vk_location(LUMSL_POSITION)]
    float3 m_WorldPosition;

    [vk_location(LUMSL_NORMAL)]
    float3 m_Normal : NORMAL;

    [vk_location(LUMSL_TEXCOORD)]
    float2 m_UV : TEXCOORD0;
};

struct MaterialPushConstant
{
    float4x4 m_Matrix;
    uint m_MaterialIndex;
    uint _m_Pad0;
    uint _m_Pad1;
    uint _m_Pad2;
};

[vk_push_constant]
MaterialPushConstant pc_Draw;

struct CameraData
{
    float4x4 m_View;
    float4x4 m_Projection;
    float4x4 m_InvertedProjection;
    float4 m_Position;
};

[vk_binding(LUMSB_CAMERA_DATA, 0)]
ConstantBuffer<CameraData> u_CameraData : register(b0, space0);

struct MaterialData
{
    float4 m_BaseColor;
    float m_Roughness;
    float m_Metalness;
};

[vk_binding(LUMSB_MATERIAL_DATA, 0)]
StructuredBuffer<MaterialData> u_MaterialData : register(t1, space0);

[shader("vertex")]
VertexOutput VertexMain(VertexInput input)
{
    float4x4 mvp = mul(u_CameraData.m_Projection, mul(u_CameraData.m_View, pc_Draw.m_Matrix));

    VertexOutput output;
    output.sv_Position = mul(mvp, float4(input.m_Position, 1.0));
    output.m_WorldPosition = mul(pc_Draw.m_Matrix, float4(input.m_Position, 1.0)).xyz;
    output.m_UV = input.m_UV;

    float3x3 normalMatrix = transpose(inverse((float3x3)pc_Draw.m_Matrix));
    output.m_Normal = mul(normalMatrix, input.m_Normal);

    return output;
}

struct FragmentInput
{
    [vk_location(LUMSL_POSITION)]
    float3 m_WorldPosition;

    [vk_location(LUMSL_NORMAL)]
    float3 m_Normal : NORMAL;

    [vk_location(LUMSL_TEXCOORD)]
    float2 m_UV : TEXCOORD0;
};

struct FragmentOutput
{

    [vk_location(0)]
    float4 sv_Albedo : SV_Target0;

    [vk_location(1)]
    float4 sv_Normal : SV_Target1;
};

[shader("fragment")]
FragmentOutput FragmentMain(FragmentInput input)
{
    FragmentOutput output;
    MaterialData materialData = u_MaterialData[pc_Draw.m_MaterialIndex];
    output.sv_Albedo = float4(materialData.m_BaseColor.rgb, max(materialData.m_Roughness, 0.04));
    output.sv_Normal = float4(normalize(input.m_Normal), max(materialData.m_Metalness, 0.04));
    return output;
}
