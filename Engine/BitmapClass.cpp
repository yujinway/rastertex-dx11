#include "BitmapClass.h"

BitmapClass::BitmapClass()
{
    m_vertexBuffer = 0;
    m_indexBuffer = 0;
    m_Texture = 0;
}

BitmapClass::BitmapClass(const BitmapClass&)
{
}

BitmapClass::~BitmapClass()
{
}

bool BitmapClass::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int screenWidth, int screenHeight,
                             char* textureFilename, int renderX, int renderY)
{
    bool result;

    // 화면 크기는 픽셀 좌표를 DirectX 화면 좌표로 바꿀 때 필요하다.
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;

    m_renderX = renderX;
    m_renderY = renderY;

    result = InitializeBuffers(device);
    if (!result)
    {
        return false;
    }

    result = LoadTexture(device, deviceContext, textureFilename);
    if (!result)
    {
        return false;
    }

    return true;
}

void BitmapClass::Shutdown()
{
    ReleaseTexture();
    ShutdownBuffers();
    return;
}

bool BitmapClass::Render(ID3D11DeviceContext* deviceContext)
{
    bool result;

    // 위치가 바뀌었으면 정점 버퍼부터 새 좌표로 갱신한 뒤 파이프라인에 올린다.
    result = UpdateBuffers(deviceContext);
    if (!result)
    {
        return false;
    }

    RenderBuffers(deviceContext);

    return true;
}

int BitmapClass::GetIndexCount()
{
    return m_indexCount;
}

ID3D11ShaderResourceView* BitmapClass::GetTexture()
{
    return m_Texture->GetTexture();
}

bool BitmapClass::InitializeBuffers(ID3D11Device* device)
{
    VertexType* vertices;
    unsigned long* indices;
    D3D11_BUFFER_DESC vertexBufferDesc, indexBufferDesc;
    D3D11_SUBRESOURCE_DATA vertexData, indexData;
    HRESULT result;
    int i;

    // 화면 좌표로는 나올 수 없는 값이라, 첫 UpdateBuffers에서 반드시 정점 버퍼가 채워진다.
    m_prevPosX = -1;
    m_prevPosY = -1;

    // 사각형 하나 = 삼각형 두 개 = 정점 6개.
    m_vertexCount = 6;
    m_indexCount = m_vertexCount;

    vertices = new VertexType[m_vertexCount];
    if (!vertices)
    {
        return false;
    }

    indices = new unsigned long[m_indexCount];
    if (!indices)
    {
        return false;
    }

    // 실제 좌표는 UpdateBuffers에서 채우므로 지금은 0으로 비워 둔다.
    memset(vertices, 0, (sizeof(VertexType) * m_vertexCount));

    for (i = 0; i < m_indexCount; i++)
    {
        indices[i] = i;
    }

    // ModelClass와의 핵심 차이. CPU가 매 프레임 내용을 고쳐 쓸 수 있도록 동적 정점 버퍼로 만든다.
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

    // 인덱스는 위치가 바뀌어도 항상 0~5 그대로라서 기존처럼 정적 버퍼면 충분하다.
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

void BitmapClass::ShutdownBuffers()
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

bool BitmapClass::UpdateBuffers(ID3D11DeviceContext* deviceContext)
{
    float left, right, top, bottom;
    VertexType* vertices;
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    VertexType* dataPtr;
    HRESULT result;

    // 지난번과 같은 위치면 버퍼를 건드리지 않는다. 동적 버퍼 갱신도 공짜가 아니다.
    if ((m_prevPosX == m_renderX) && (m_prevPosY == m_renderY))
    {
        return true;
    }

    m_prevPosX = m_renderX;
    m_prevPosY = m_renderY;

    vertices = new VertexType[m_vertexCount];
    if (!vertices)
    {
        return false;
    }

    // 픽셀 좌표(좌상단 원점, 아래로 +Y)를 DirectX 화면 좌표(중앙 원점, 위로 +Y)로 변환한다.
    left = (float)((m_screenWidth / 2) * -1) + (float)m_renderX;
    right = left + (float)m_bitmapWidth;
    top = (float)(m_screenHeight / 2) - (float)m_renderY;
    bottom = top - (float)m_bitmapHeight;

    // 뒷면 컬링에 걸리지 않도록 두 삼각형 모두 시계 방향으로 감는다.
    vertices[0].position = XMFLOAT3(left, top, 0.0f);      // 좌상단
    vertices[0].texture = XMFLOAT2(0.0f, 0.0f);

    vertices[1].position = XMFLOAT3(right, bottom, 0.0f);  // 우하단
    vertices[1].texture = XMFLOAT2(1.0f, 1.0f);

    vertices[2].position = XMFLOAT3(left, bottom, 0.0f);   // 좌하단
    vertices[2].texture = XMFLOAT2(0.0f, 1.0f);

    vertices[3].position = XMFLOAT3(left, top, 0.0f);      // 좌상단
    vertices[3].texture = XMFLOAT2(0.0f, 0.0f);

    vertices[4].position = XMFLOAT3(right, top, 0.0f);     // 우상단
    vertices[4].texture = XMFLOAT2(1.0f, 0.0f);

    vertices[5].position = XMFLOAT3(right, bottom, 0.0f);  // 우하단
    vertices[5].texture = XMFLOAT2(1.0f, 1.0f);

    // 정점 버퍼에 쓸 수 있도록 잠근다. WRITE_DISCARD는 이전 내용을 버리고 통째로 새로 쓰겠다는 뜻이다.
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

void BitmapClass::RenderBuffers(ID3D11DeviceContext* deviceContext)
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

bool BitmapClass::LoadTexture(ID3D11Device* device, ID3D11DeviceContext* deviceContext, char* filename)
{
    bool result;

    m_Texture = new TextureClass;

    result = m_Texture->Initialize(device, deviceContext, filename);
    if (!result)
    {
        return false;
    }

    // 텍스처의 픽셀 크기를 그대로 화면에 그릴 크기로 쓴다.
    m_bitmapWidth = m_Texture->GetWidth();
    m_bitmapHeight = m_Texture->GetHeight();

    return true;
}

void BitmapClass::ReleaseTexture()
{
    if (m_Texture)
    {
        m_Texture->Shutdown();
        delete m_Texture;
        m_Texture = 0;
    }

    return;
}

void BitmapClass::SetRenderLocation(int x, int y)
{
    m_renderX = x;
    m_renderY = y;
    return;
}
