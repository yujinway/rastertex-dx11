#pragma once

#include "FontClass.h"

// 문장 하나를 화면에 그리기 위한 정점/인덱스 버퍼를 가진 클래스. 문장마다 하나씩 만든다.
class TextClass
{
private:
    // FontClass::VertexType과 구조가 같아야 한다.
    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT2 texture;
    };

public:
    TextClass();
    TextClass(const TextClass&);
    ~TextClass();

    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, int, int, int, FontClass*, char*, int, int, float, float, float);
    void Shutdown();
    void Render(ID3D11DeviceContext*);

    int GetIndexCount();

    bool UpdateText(ID3D11DeviceContext*, FontClass*, char*, int, int, float, float, float);
    XMFLOAT4 GetPixelColor();

private:
    bool InitializeBuffers(ID3D11Device*, ID3D11DeviceContext*, FontClass*, char*, int, int, float, float, float);
    void ShutdownBuffers();
    void RenderBuffers(ID3D11DeviceContext*);

private:
    ID3D11Buffer *m_vertexBuffer, *m_indexBuffer;
    int m_screenWidth, m_screenHeight, m_maxLength, m_vertexCount, m_indexCount;
    XMFLOAT4 m_pixelColor;
};
