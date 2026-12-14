struct CameraData
{
    float4x4 m_View;
    float4x4 m_Projection;
    float4x4 m_InvertedProjection;
    float4 m_Position;
};

struct MaterialPushConstant
{
    float4x4 m_Matrix;
    uint m_MaterialIndex;
    uint _m_Pad0;
    uint _m_Pad1;
    uint _m_Pad2;
};

struct MaterialData
{
    float4 m_BaseColor;
    float m_Roughness;
    float m_Metalness;
};

// Lights

struct DirectionalLight
{
    float4 m_Direction;
    float4 m_Color;
    float m_Intensity;
};

