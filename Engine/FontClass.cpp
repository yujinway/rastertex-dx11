#include "FontClass.h"

FontClass::FontClass()
{
    m_Font = 0;
    m_Texture = 0;
}

FontClass::FontClass(const FontClass&)
{
}

FontClass::~FontClass()
{
}

bool FontClass::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int fontChoice)
{
    char fontFilename[128];
    char fontTextureFilename[128];
    bool result;

    // 나중에 폰트를 늘릴 수 있도록 번호로 고른다. 지금은 0번 하나뿐이라 잘못된 번호가 와도 0번을 쓴다.
    switch (fontChoice)
    {
        case 0:
        {
            strcpy_s(fontFilename, "../data/font/font01.txt");
            strcpy_s(fontTextureFilename, "../data/font/font01.tga");
            m_fontHeight = 32.0f;
            m_spaceSize = 3;
            break;
        }
        default:
        {
            strcpy_s(fontFilename, "../data/font/font01.txt");
            strcpy_s(fontTextureFilename, "../data/font/font01.tga");
            m_fontHeight = 32.0f;
            m_spaceSize = 3;
            break;
        }
    }

    result = LoadFontData(fontFilename);
    if (!result)
    {
        return false;
    }

    result = LoadTexture(device, deviceContext, fontTextureFilename);
    if (!result)
    {
        return false;
    }

    return true;
}

void FontClass::Shutdown()
{
    ReleaseTexture();
    ReleaseFontData();

    return;
}

bool FontClass::LoadFontData(char* filename)
{
    ifstream fin;
    int i;
    char temp;

    // 텍스처에 들어 있는 글자는 아스키 32(공백)부터 126(~)까지 95개다.
    m_Font = new FontType[95];

    fin.open(filename);
    if (fin.fail())
    {
        return false;
    }

    for (i = 0; i < 95; i++)
    {
        // 각 줄 앞의 "아스키 코드"와 "문자"는 필요 없으므로, 공백이 나올 때까지 읽어 버리는 것을 두 번 한다.
        fin.get(temp);
        while (temp != ' ')
        {
            fin.get(temp);
        }
        fin.get(temp);
        while (temp != ' ')
        {
            fin.get(temp);
        }

        fin >> m_Font[i].left;
        fin >> m_Font[i].right;
        fin >> m_Font[i].size;
    }

    fin.close();

    return true;
}

void FontClass::ReleaseFontData()
{
    if (m_Font)
    {
        delete[] m_Font;
        m_Font = 0;
    }

    return;
}

bool FontClass::LoadTexture(ID3D11Device* device, ID3D11DeviceContext* deviceContext, char* filename)
{
    bool result;

    m_Texture = new TextureClass;

    result = m_Texture->Initialize(device, deviceContext, filename);
    if (!result)
    {
        return false;
    }

    return true;
}

void FontClass::ReleaseTexture()
{
    if (m_Texture)
    {
        m_Texture->Shutdown();
        delete m_Texture;
        m_Texture = 0;
    }

    return;
}

ID3D11ShaderResourceView* FontClass::GetTexture()
{
    return m_Texture->GetTexture();
}

void FontClass::BuildVertexArray(void* vertices, char* sentence, float drawX, float drawY)
{
    VertexType* vertexPtr;
    int numLetters, index, i, letter;

    // TextClass가 넘겨준 빈 배열을 이 클래스의 VertexType 배열로 보고 채운다. 그래서 두 클래스의 VertexType 구조가 같아야 한다.
    vertexPtr = (VertexType*)vertices;

    numLetters = (int)strlen(sentence);

    index = 0;

    for (i = 0; i < numLetters; i++)
    {
        // m_Font 배열은 공백(아스키 32)부터 시작하므로 32를 빼야 배열 인덱스가 된다. 'A'(65)는 33번 칸이다.
        letter = ((int)sentence[i]) - 32;

        // 공백은 그릴 것이 없으므로 사각형을 만들지 않고 x 위치만 옮긴다.
        if (letter == 0)
        {
            drawX = drawX + m_spaceSize;
        }
        else
        {
            // 글자 하나 = 삼각형 2개 = 정점 6개. U는 폰트 데이터의 left/right를, V는 텍스처 높이 전체(0~1)를 쓴다.
            // 첫 번째 삼각형
            vertexPtr[index].position = XMFLOAT3(drawX, drawY, 0.0f);  // 왼쪽 위
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].left, 0.0f);
            index++;

            vertexPtr[index].position = XMFLOAT3((drawX + m_Font[letter].size), (drawY - m_fontHeight), 0.0f);  // 오른쪽 아래
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].right, 1.0f);
            index++;

            vertexPtr[index].position = XMFLOAT3(drawX, (drawY - m_fontHeight), 0.0f);  // 왼쪽 아래
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].left, 1.0f);
            index++;

            // 두 번째 삼각형
            vertexPtr[index].position = XMFLOAT3(drawX, drawY, 0.0f);  // 왼쪽 위
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].left, 0.0f);
            index++;

            vertexPtr[index].position = XMFLOAT3(drawX + m_Font[letter].size, drawY, 0.0f);  // 오른쪽 위
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].right, 0.0f);
            index++;

            vertexPtr[index].position = XMFLOAT3((drawX + m_Font[letter].size), (drawY - m_fontHeight), 0.0f);  // 오른쪽 아래
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].right, 1.0f);
            index++;

            // 다음 글자는 이 글자 너비 + 1픽셀(자간)만큼 오른쪽에서 시작한다.
            drawX = drawX + m_Font[letter].size + 1.0f;
        }
    }

    return;
}

// 문장의 픽셀 너비를 BuildVertexArray와 같은 규칙으로 계산한다. 문장을 가운데 정렬할 때 쓴다.
int FontClass::GetSentencePixelLength(char* sentence)
{
    int pixelLength, numLetters, i, letter;

    pixelLength = 0;
    numLetters = (int)strlen(sentence);

    for (i = 0; i < numLetters; i++)
    {
        letter = ((int)sentence[i]) - 32;

        if (letter == 0)
        {
            pixelLength += m_spaceSize;
        }
        else
        {
            pixelLength += (m_Font[letter].size + 1);
        }
    }

    return pixelLength;
}

int FontClass::GetFontHeight()
{
    return (int)m_fontHeight;
}
