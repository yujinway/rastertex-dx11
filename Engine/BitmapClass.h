#pragma once

#include <d3d11.h>
#include <directxmath.h>
#include "textureclass.h"
using namespace DirectX;

class BitmapClass
{
private:
    // 2D 이미지는 조명을 받지 않으므로 법선 없이 위치와 텍스처 좌표만 있으면 된다.
    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT2 texture;
    };

public:
    BitmapClass();
    BitmapClass(const BitmapClass&);
    ~BitmapClass();

    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, int, int, char*, int, int);
    void Shutdown();
    bool Render(ID3D11DeviceContext*);

    int GetIndexCount();
    ID3D11ShaderResourceView* GetTexture();

    void SetRenderLocation(int, int);

private:
    bool InitializeBuffers(ID3D11Device*);
    void ShutdownBuffers();
    bool UpdateBuffers(ID3D11DeviceContext*);
    void RenderBuffers(ID3D11DeviceContext*);

    bool LoadTexture(ID3D11Device*, ID3D11DeviceContext*, char*);
    void ReleaseTexture();

private:
    ID3D11Buffer* m_vertexBuffer;
    ID3D11Buffer* m_indexBuffer;
    int m_vertexCount;
    int m_indexCount;
    int m_screenWidth, m_screenHeight;
    int m_bitmapWidth, m_bitmapHeight;
    // 이번에 그릴 위치(render)와 지난번에 그린 위치(prevPos). 둘이 같으면 정점 버퍼 갱신을 건너뛴다.
    int m_renderX, m_renderY;
    int m_prevPosX, m_prevPosY;

    TextureClass* m_Texture;
};
