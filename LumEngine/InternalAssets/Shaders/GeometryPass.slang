struct VertexInput {
    [vk_location(0)] float3 m_Position : POSITION;
    [vk_location(1)] float3 m_Normal : NORMAL;
    [vk_location(2)] float2 m_UV : TEXCOORD0;
};

struct VertexOutput {
    float4 sv_Position : SV_Position;
    [vk_location(0)] float3 m_WorldPosition;
    [vk_location(1)] float2 m_UV : TEXCOORD0;
};

struct MaterialPushConstant {
    float4x4 m_Matrix;
    uint m_MaterialIndex;
    uint _m_Pad0;
    uint _m_Pad1;
    uint _m_Pad2;
};
[vk_push_constant] MaterialPushConstant pc_Model;

struct CameraData {
    float4x4 m_View;
    float4x4 m_Projection;
    float4x4 m_InvertedProjection;
    float4 m_Position;
};
[vk_binding(0, 0)] ConstantBuffer<CameraData> u_CameraData : register(b0, space0);

[shader("vertex")]
VertexOutput VertexMain(VertexInput input) {

    float4x4 mvp = mul(u_CameraData.m_Projection, mul(u_CameraData.m_View, pc_Draw.m_Matrix));

    VertexOutput out;
    out.sv_Position = mul(mvp, float4(input.m_Position, 1.0));
    out.m_WorldPosition = mul(pc_Draw.m_Matrix, float4(input.m_Position, 1.0)).xyz;
    out.m_UV = input.m_UV;
    
    return out;

}



struct FragmentInput {
    [vk_location(0)] float3 m_WorldPosition;
    [vk_location(1)] float2 m_UV : TEXCOORD0;
};

struct FragmentOutput {
    [vk_location(0)] float4 sv_Albedo : SV_Target0;
};

[vk_push_constant] MaterialPushConstant pc_Draw;

struct MaterialData {
    float4 m_BaseColor;
    float m_Roughness;
    float m_Metalness;
};
[vk_binding(1, 0)] StructuredBuffer<MaterialData> u_MaterialData : register(t1, space0);

[shader("fragment")]
FragmentOutput FragmentMain(FragmentInput input) {

    FragmentOutput out;
    out.sv_Albedo = u_MaterialData[pc_Draw.m_MaterialIndex].m_BaseColor;
    return out;

}
