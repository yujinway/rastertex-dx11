#pragma once

#include <d3d11.h>
#include <directxmath.h>
#include <fstream>
#include "TextureClass.h"
using namespace DirectX;
using namespace std;

// BitmapClass와 거의 같다. 텍스처를 한 장이 아니라 배열로 들고 시간에 맞춰 차례로 바꿔 보여 준다는 점만 다르다.
class SpriteClass
{
private:
    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT2 texture;
    };

public:
    SpriteClass();
    SpriteClass(const SpriteClass&);
    ~SpriteClass();

    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, int, int, char*, int, int);
    void Shutdown();
    bool Render(ID3D11DeviceContext*);

    // 지난 프레임이 걸린 시간(초)을 매 프레임 받아서 애니메이션을 진행시킨다.
    void Update(float);

    int GetIndexCount();
    ID3D11ShaderResourceView* GetTexture();

    void SetRenderLocation(int, int);

private:
    bool InitializeBuffers(ID3D11Device*);
    void ShutdownBuffers();
    bool UpdateBuffers(ID3D11DeviceContext*);
    void RenderBuffers(ID3D11DeviceContext*);

    bool LoadTextures(ID3D11Device*, ID3D11DeviceContext*, char*);
    void ReleaseTextures();

private:
    ID3D11Buffer* m_vertexBuffer;
    ID3D11Buffer* m_indexBuffer;
    int m_vertexCount;
    int m_indexCount;
    int m_screenWidth, m_screenHeight;
    int m_bitmapWidth, m_bitmapHeight;
    int m_renderX, m_renderY;
    int m_prevPosX, m_prevPosY;

    TextureClass* m_Textures;
    int m_textureCount;
    int m_currentTexture; // 지금 화면에 보여 줄 텍스처의 배열 인덱스

    float m_frameTime; // 현재 그림을 보여 주기 시작한 뒤로 쌓인 시간(초)
    float m_cycleTime; // 그림 한 장을 보여 줄 시간(초). 이 시간이 지나면 다음 그림으로 넘어간다.
};
