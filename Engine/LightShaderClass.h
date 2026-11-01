#pragma once

#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <fstream>

using namespace DirectX;
using namespace std;

// 셰이더가 처리할 점광원 개수. light.vs, light.ps의 #define NUM_LIGHTS와 반드시 같아야 한다.
const int NUM_LIGHTS = 4;

class LightShaderClass
{
private:
    struct MatrixBufferType
    {
        XMMATRIX world;
        XMMATRIX view;
        XMMATRIX projection;
    };

    // 픽셀 셰이더의 LightColorBuffer와 메모리 배치가 같아야 한다.
    struct LightColorBufferType
    {
        XMFLOAT4 diffuseColor[NUM_LIGHTS];
    };

    // 정점 셰이더의 LightPositionBuffer와 메모리 배치가 같아야 한다.
    // XMFLOAT4라서 원소당 16바이트 -> 16의 배수 규칙을 자동으로 만족한다.
    struct LightPositionBufferType
    {
        XMFLOAT4 lightPosition[NUM_LIGHTS];
    };

public:
    LightShaderClass();
    LightShaderClass(const LightShaderClass&);
    ~LightShaderClass();

    bool Initialize(ID3D11Device* device, HWND hwnd);
    void Shutdown();
    bool Render(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix,
                XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture,
                XMFLOAT4 diffuseColor[], XMFLOAT4 lightPosition[]);

private:
    bool InitializeShader(ID3D11Device* device, HWND hwnd, WCHAR* vsFilename, WCHAR* psFilename);
    void ShutdownShader();
    void OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, WCHAR* shaderFilename);

    bool SetShaderParameters(ID3D11DeviceContext* deviceContext, XMMATRIX worldMatrix, XMMATRIX viewMatrix,
                             XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture,
                             XMFLOAT4 diffuseColor[], XMFLOAT4 lightPosition[]);
    void RenderShader(ID3D11DeviceContext* deviceContext, int indexCount);

private:
    ID3D11VertexShader* m_vertexShader;
    ID3D11PixelShader* m_pixelShader;
    ID3D11InputLayout* m_layout;
    ID3D11SamplerState* m_sampleState;
    ID3D11Buffer* m_matrixBuffer;

    ID3D11Buffer* m_lightColorBuffer;
    ID3D11Buffer* m_lightPositionBuffer;
};
