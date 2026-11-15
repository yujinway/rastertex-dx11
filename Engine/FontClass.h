#pragma once

#include <directxmath.h>
#include <fstream>
using namespace DirectX;
using namespace std;

#include "TextureClass.h"

class FontClass
{
private:
    // font01.txt의 한 줄. left/right는 폰트 텍스처에서 글자가 시작하고 끝나는 U 좌표, size는 글자의 픽셀 너비다.
    struct FontType
    {
        float left, right;
        int size;
    };

    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT2 texture;
    };

public:
    FontClass();
    FontClass(const FontClass&);
    ~FontClass();

    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, int);
    void Shutdown();

    ID3D11ShaderResourceView* GetTexture();

    // 문장을 받아 글자마다 사각형(정점 6개)을 만들어 vertices 배열에 채운다. 버퍼는 만들지 않는다.
    void BuildVertexArray(void*, char*, float, float);
    int GetSentencePixelLength(char*);
    int GetFontHeight();

private:
    bool LoadFontData(char*);
    void ReleaseFontData();
    bool LoadTexture(ID3D11Device*, ID3D11DeviceContext*, char*);
    void ReleaseTexture();

private:
    FontType* m_Font;
    TextureClass* m_Texture;
    float m_fontHeight;
    int m_spaceSize;
};
