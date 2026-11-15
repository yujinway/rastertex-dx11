#include "ApplicationClass.h"


ApplicationClass::ApplicationClass()
{
    m_Direct3D = 0;
    m_Camera = 0;
    m_FontShader = 0;
    m_Font = 0;
    m_TextString1 = 0;
    m_TextString2 = 0;
}


ApplicationClass::ApplicationClass(const ApplicationClass& other)
{
}


ApplicationClass::~ApplicationClass()
{
}


bool ApplicationClass::Initialize(int screenWidth, int screenHeight, HWND hwnd)
{
    char testString1[32], testString2[32];
    bool result;

    m_Direct3D = new D3DClass;
    if (!m_Direct3D)
    {
        return false;
    }

    result = m_Direct3D->Initialize(screenWidth, screenHeight, VSYNC_ENABLED, hwnd, FULL_SCREEN, SCREEN_DEPTH,
                                    SCREEN_NEAR);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize Direct3D.", L"Error", MB_OK);
        return false;
    }

    m_Camera = new CameraClass;
    if (!m_Camera)
    {
        return false;
    }

    // 카메라가 움직이지 않으므로 뷰 행렬은 여기서 한 번만 만들어 둔다.
    m_Camera->SetPosition(0.0f, 0.0f, -10.0f);
    m_Camera->Render();

    m_FontShader = new FontShaderClass;

    result = m_FontShader->Initialize(m_Direct3D->GetDevice(), hwnd);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the font shader object.", L"Error", MB_OK);
        return false;
    }

    // 폰트 텍스처와 글자 위치 정보는 모든 문장이 같이 쓰므로 FontClass는 하나만 만든다.
    m_Font = new FontClass;

    result = m_Font->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), 0);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the font object.", L"Error", MB_OK);
        return false;
    }

    strcpy_s(testString1, "Hello");
    strcpy_s(testString2, "Goodbye");

    // 문장마다 TextClass를 하나씩 만든다. 인자: 최대 글자 수 32, 문장, 화면 위치 (x, y), 글자 색 (r, g, b)
    m_TextString1 = new TextClass;

    result = m_TextString1->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), screenWidth,
                                       screenHeight, 32, m_Font, testString1, 10, 10, 0.0f, 1.0f, 0.0f);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the first text object.", L"Error", MB_OK);
        return false;
    }

    m_TextString2 = new TextClass;

    result = m_TextString2->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), screenWidth,
                                       screenHeight, 32, m_Font, testString2, 10, 50, 1.0f, 1.0f, 0.0f);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the second text object.", L"Error", MB_OK);
        return false;
    }

    return true;
}


void ApplicationClass::Shutdown()
{
    if (m_TextString2)
    {
        m_TextString2->Shutdown();
        delete m_TextString2;
        m_TextString2 = 0;
    }

    if (m_TextString1)
    {
        m_TextString1->Shutdown();
        delete m_TextString1;
        m_TextString1 = 0;
    }

    if (m_Font)
    {
        m_Font->Shutdown();
        delete m_Font;
        m_Font = 0;
    }

    if (m_FontShader)
    {
        m_FontShader->Shutdown();
        delete m_FontShader;
        m_FontShader = 0;
    }

    if (m_Camera)
    {
        delete m_Camera;
        m_Camera = 0;
    }

    if (m_Direct3D)
    {
        m_Direct3D->Shutdown();
        delete m_Direct3D;
        m_Direct3D = 0;
    }

    return;
}


bool ApplicationClass::Frame()
{
    bool result;

    result = Render();
    if (!result)
    {
        return false;
    }

    return true;
}


bool ApplicationClass::Render()
{
    XMMATRIX worldMatrix, viewMatrix, orthoMatrix;
    bool result;

    m_Direct3D->BeginScene(0.0f, 0.0f, 0.0f, 1.0f);

    m_Direct3D->GetWorldMatrix(worldMatrix);
    m_Camera->GetViewMatrix(viewMatrix);
    m_Direct3D->GetOrthoMatrix(orthoMatrix);

    // 2D 렌더링이므로 Z 버퍼를 끄고, 글자 주변의 검은 바탕이 투명하게 보이도록 알파 블렌딩을 켠다.
    m_Direct3D->TurnZBufferOff();
    m_Direct3D->EnableAlphaBlending();

    // 문장 버퍼를 파이프라인에 올리고, 같은 폰트 텍스처에 문장마다 다른 색을 넘겨 그린다.
    m_TextString1->Render(m_Direct3D->GetDeviceContext());

    result = m_FontShader->Render(m_Direct3D->GetDeviceContext(), m_TextString1->GetIndexCount(), worldMatrix,
                                  viewMatrix, orthoMatrix, m_Font->GetTexture(), m_TextString1->GetPixelColor());
    if (!result)
    {
        return false;
    }

    m_TextString2->Render(m_Direct3D->GetDeviceContext());

    result = m_FontShader->Render(m_Direct3D->GetDeviceContext(), m_TextString2->GetIndexCount(), worldMatrix,
                                  viewMatrix, orthoMatrix, m_Font->GetTexture(), m_TextString2->GetPixelColor());
    if (!result)
    {
        return false;
    }

    // 다음 프레임의 3D 렌더링을 위해 원래 상태로 되돌린다.
    m_Direct3D->TurnZBufferOn();
    m_Direct3D->DisableAlphaBlending();

    m_Direct3D->EndScene();

    return true;
}
