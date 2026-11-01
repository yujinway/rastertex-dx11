// DEFINES
// 셰이더가 처리할 점광원 개수. light.ps, LightShaderClass.h의 NUM_LIGHTS와 반드시 같아야 한다.
#define NUM_LIGHTS 4

// GLOBALS
cbuffer MatrixBuffer
{
	matrix worldMatrix;
	matrix viewMatrix;
	matrix projectionMatrix;
};

// 점광원들의 월드 위치 배열. float4로 두면 원소 하나가 16바이트라 패딩 걱정이 없다.
cbuffer LightPositionBuffer
{
	float4 lightPosition[NUM_LIGHTS];
};

// TYPEDEFS
struct VertexInputType
{
	float4 position : POSITION;
	float2 tex : TEXCOORD0;
	float3 normal : NORMAL;
};

struct PixelInputType
{
	float4 position : SV_POSITION;
	float2 tex : TEXCOORD0;
	float3 normal : NORMAL;
	// 정점 -> 각 광원 방향 벡터. 배열이라 TEXCOORD1부터 TEXCOORD4까지 차지한다.
	float3 lightPos[NUM_LIGHTS] : TEXCOORD1;
};

// Vertex Shader
PixelInputType LightVertexShader(VertexInputType input)
{
	PixelInputType output;
	float4 worldPosition;
	int i;

	// 올바른 행렬 계산을 위해 위치 벡터를 4성분으로 만든다.
	input.position.w = 1.0f;

	// 월드, 뷰, 투영 행렬에 대해 정점의 위치를 계산한다.
	output.position = mul(input.position, worldMatrix);
	output.position = mul(output.position, viewMatrix);
	output.position = mul(output.position, projectionMatrix);

	// 픽셀 셰이더를 위해 텍스처 좌표를 저장한다.
	output.tex = input.tex;

	// 법선 벡터를 월드 행렬에 대해서만 계산한다.
	output.normal = mul(input.normal, (float3x3)worldMatrix);

	// 법선 벡터를 정규화한다.
	output.normal = normalize(output.normal);

	// 월드 공간에서의 정점 위치를 계산한다.
	worldPosition = mul(input.position, worldMatrix);

	for (i = 0; i < NUM_LIGHTS; i++)
	{
		// 광원 위치 - 정점 위치 = 정점에서 광원을 바라보는 방향.
		output.lightPos[i] = lightPosition[i].xyz - worldPosition.xyz;

		// 방향만 필요하므로 정규화한다.
		output.lightPos[i] = normalize(output.lightPos[i]);
	}

	return output;
}
