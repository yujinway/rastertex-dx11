#include "SpriteClass.h"

SpriteClass::SpriteClass()
{
    m_vertexBuffer = 0;
    m_indexBuffer = 0;
    m_Textures = 0;
}

SpriteClass::SpriteClass(const SpriteClass&)
{
}

SpriteClass::~SpriteClass()
{
}

bool SpriteClass::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int screenWidth, int screenHeight,
                             char* spriteFilename, int renderX, int renderY)
{
    bool result;

    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;

    m_renderX = renderX;
    m_renderY = renderY;

    m_frameTime = 0;

    result = InitializeBuffers(device);
    if (!result)
    {
        return false;
    }

    // BitmapClass는 텍스처 파일 경로를 직접 받았지만 여기서는 스프라이트 정의 파일을 받아 그 안에 적힌 텍스처들을 읽는다.
    result = LoadTextures(device, deviceContext, spriteFilename);
    if (!result)
    {
        return false;
    }

    return true;
}

void SpriteClass::Shutdown()
{
    ReleaseTextures();
    ShutdownBuffers();
    return;
}

bool SpriteClass::Render(ID3D11DeviceContext* deviceContext)
{
    bool result;

    result = UpdateBuffers(deviceContext);
    if (!result)
    {
        return false;
    }

    RenderBuffers(deviceContext);

    return true;
}

void SpriteClass::Update(float frameTime)
{
    m_frameTime += frameTime;

    if (m_frameTime >= m_cycleTime)
    {
        // 0으로 리셋하지 않고 cycleTime만큼만 뺀다. 넘친 시간을 버리지 않아야 애니메이션 속도가 정확하게 유지된다.
        m_frameTime -= m_cycleTime;

        m_currentTexture++;

        // 마지막 그림 다음에는 첫 그림으로 돌아가 계속 반복한다.
        if (m_currentTexture == m_textureCount)
        {
            m_currentTexture = 0;
        }
    }

    return;
}

int SpriteClass::GetIndexCount()
{
    return m_indexCount;
}

ID3D11ShaderResourceView* SpriteClass::GetTexture()
{
    // 셰이더에는 배열 중 지금 차례인 텍스처 한 장만 넘긴다.
    return m_Textures[m_currentTexture].GetTexture();
}

// InitializeBuffers부터 RenderBuffers까지는 BitmapClass와 똑같다. 동적 정점 버퍼로 사각형 하나를 그린다.
bool SpriteClass::InitializeBuffers(ID3D11Device* device)
{
    VertexType* vertices;
    unsigned long* indices;
    D3D11_BUFFER_DESC vertexBufferDesc, indexBufferDesc;
    D3D11_SUBRESOURCE_DATA vertexData, indexData;
    HRESULT result;
    int i;

    m_prevPosX = -1;
    m_prevPosY = -1;

    m_vertexCount = 6;
    m_indexCount = m_vertexCount;

    vertices = new VertexType[m_vertexCount];
    indices = new unsigned long[m_indexCount];

    memset(vertices, 0, (sizeof(VertexType) * m_vertexCount));

    for (i = 0; i < m_indexCount; i++)
    {
        indices[i] = i;
    }

    vertexBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    vertexBufferDesc.ByteWidth = sizeof(VertexType) * m_vertexCount;
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vertexBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    vertexBufferDesc.MiscFlags = 0;
    vertexBufferDesc.StructureByteStride = 0;

    vertexData.pSysMem = vertices;
    vertexData.SysMemPitch = 0;
    vertexData.SysMemSlicePitch = 0;

    result = device->CreateBuffer(&vertexBufferDesc, &vertexData, &m_vertexBuffer);
    if (FAILED(result))
    {
        return false;
    }

    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    indexBufferDesc.CPUAccessFlags = 0;
    indexBufferDesc.MiscFlags = 0;
    indexBufferDesc.StructureByteStride = 0;

    indexData.pSysMem = indices;
    indexData.SysMemPitch = 0;
    indexData.SysMemSlicePitch = 0;

    result = device->CreateBuffer(&indexBufferDesc, &indexData, &m_indexBuffer);
    if (FAILED(result))
    {
        return false;
    }

    delete [] vertices;
    vertices = 0;

    delete [] indices;
    indices = 0;

    return true;
}

void SpriteClass::ShutdownBuffers()
{
    if (m_indexBuffer)
    {
        m_indexBuffer->Release();
        m_indexBuffer = 0;
    }

    if (m_vertexBuffer)
    {
        m_vertexBuffer->Release();
        m_vertexBuffer = 0;
    }

    return;
}

bool SpriteClass::UpdateBuffers(ID3D11DeviceContext* deviceContext)
{
    float left, right, top, bottom;
    VertexType* vertices;
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    VertexType* dataPtr;
    HRESULT result;

    if ((m_prevPosX == m_renderX) && (m_prevPosY == m_renderY))
    {
        return true;
    }

    m_prevPosX = m_renderX;
    m_prevPosY = m_renderY;

    vertices = new VertexType[m_vertexCount];

    left = (float)((m_screenWidth / 2) * -1) + (float)m_renderX;
    right = left + (float)m_bitmapWidth;
    top = (float)(m_screenHeight / 2) - (float)m_renderY;
    bottom = top - (float)m_bitmapHeight;

    vertices[0].position = XMFLOAT3(left, top, 0.0f); // 좌상단
    vertices[0].texture = XMFLOAT2(0.0f, 0.0f);

    vertices[1].position = XMFLOAT3(right, bottom, 0.0f); // 우하단
    vertices[1].texture = XMFLOAT2(1.0f, 1.0f);

    vertices[2].position = XMFLOAT3(left, bottom, 0.0f); // 좌하단
    vertices[2].texture = XMFLOAT2(0.0f, 1.0f);

    vertices[3].position = XMFLOAT3(left, top, 0.0f); // 좌상단
    vertices[3].texture = XMFLOAT2(0.0f, 0.0f);

    vertices[4].position = XMFLOAT3(right, top, 0.0f); // 우상단
    vertices[4].texture = XMFLOAT2(1.0f, 0.0f);

    vertices[5].position = XMFLOAT3(right, bottom, 0.0f); // 우하단
    vertices[5].texture = XMFLOAT2(1.0f, 1.0f);

    result = deviceContext->Map(m_vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(result))
    {
        return false;
    }

    dataPtr = (VertexType*)mappedResource.pData;

    memcpy(dataPtr, (void*)vertices, (sizeof(VertexType) * m_vertexCount));

    deviceContext->Unmap(m_vertexBuffer, 0);

    dataPtr = 0;

    delete [] vertices;
    vertices = 0;

    return true;
}

void SpriteClass::RenderBuffers(ID3D11DeviceContext* deviceContext)
{
    unsigned int stride;
    unsigned int offset;

    stride = sizeof(VertexType);
    offset = 0;

    deviceContext->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);
    deviceContext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R32_UINT, 0);
    deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    return;
}

bool SpriteClass::LoadTextures(ID3D11Device* device, ID3D11DeviceContext* deviceContext, char* filename)
{
    char textureFilename[128];
    ifstream fin;
    int i, j;
    char input;
    bool result;

    // 정의 파일 형식: 첫 줄은 텍스처 개수, 그다음부터 한 줄에 텍스처 경로 하나씩, 마지막 줄은 그림 한 장당 표시 시간(ms).
    fin.open(filename);
    if (fin.fail())
    {
        return false;
    }

    fin >> m_textureCount;

    m_Textures = new TextureClass[m_textureCount];

    // >>는 숫자만 읽고 뒤의 줄바꿈 문자는 남겨 둔다. 그 한 글자를 버려야 다음 줄 맨 앞에서 경로를 읽기 시작한다.
    fin.get(input);

    // 경로는 한 글자씩 읽어서 줄바꿈이 나올 때까지 이어 붙인다.
    for (i = 0; i < m_textureCount; i++)
    {
        j = 0;
        fin.get(input);
        while (input != '\n')
        {
            textureFilename[j] = input;
            j++;
            fin.get(input);
        }
        textureFilename[j] = '\0';

        result = m_Textures[i].Initialize(device, deviceContext, textureFilename);
        if (!result)
        {
            return false;
        }
    }

    fin >> m_cycleTime;

    // 파일에는 밀리초(250)로 적혀 있지만 TimerClass는 초 단위로 시간을 주므로 초(0.25)로 맞춘다.
    m_cycleTime = m_cycleTime * 0.001f;

    fin.close();

    // 모든 프레임 그림의 크기가 같다고 보고 첫 번째 텍스처 크기를 사각형 크기로 쓴다.
    m_bitmapWidth = m_Textures[0].GetWidth();
    m_bitmapHeight = m_Textures[0].GetHeight();

    m_currentTexture = 0;

    return true;
}

void SpriteClass::ReleaseTextures()
{
    int i;

    if (m_Textures)
    {
        for (i = 0; i < m_textureCount; i++)
        {
            m_Textures[i].Shutdown();
        }

        // new[]로 만든 배열은 delete[]로 지운다.
        delete [] m_Textures;
        m_Textures = 0;
    }

    return;
}

void SpriteClass::SetRenderLocation(int x, int y)
{
    m_renderX = x;
    m_renderY = y;
    return;
}
