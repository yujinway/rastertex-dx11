#include "ApplicationClass.h"


ApplicationClass::ApplicationClass()
{
    m_Direct3D = 0;
    m_Camera = 0;
    m_TextureShader = 0;
    m_Bitmap = 0;
}


ApplicationClass::ApplicationClass(const ApplicationClass& other)
{
}


ApplicationClass::~ApplicationClass()
{
}


bool ApplicationClass::Initialize(int screenWidth, int screenHeight, HWND hwnd)
{
    char bitmapFilename[128];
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

    m_TextureShader = new TextureShaderClass;
    result = m_TextureShader->Initialize(m_Direct3D->GetDevice(), hwnd);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the texture shader object.", L"Error", MB_OK);
        return false;
    }

    strcpy_s(bitmapFilename, "../data/stone01.tga");

    m_Bitmap = new BitmapClass;

    // 화면 좌상단에서 오른쪽으로 50, 아래로 50 픽셀 떨어진 곳에 그린다.
    result = m_Bitmap->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), screenWidth, screenHeight,
                                  bitmapFilename, 50, 50);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the bitmap object.", L"Error", MB_OK);
        return false;
    }

    return true;
}


void ApplicationClass::Shutdown()
{
    if (m_Bitmap)
    {
        m_Bitmap->Shutdown();
        delete m_Bitmap;
        m_Bitmap = 0;
    }

    if (m_TextureShader)
    {
        m_TextureShader->Shutdown();
        delete m_TextureShader;
        m_TextureShader = 0;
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
    // 2D는 원근 투영 대신 직교 투영을 쓴다. 거리에 따라 작아지지 않으니 픽셀 크기 그대로 그려진다.
    m_Direct3D->GetOrthoMatrix(orthoMatrix);

    // 2D 렌더링을 시작하기 전에 Z 버퍼를 끈다.
    m_Direct3D->TurnZBufferOff();

    result = m_Bitmap->Render(m_Direct3D->GetDeviceContext());
    if (!result)
    {
        return false;
    }

    // 투영 행렬 자리에 직교 행렬을 넘긴다.
    result = m_TextureShader->Render(m_Direct3D->GetDeviceContext(), m_Bitmap->GetIndexCount(), worldMatrix, viewMatrix,
                                     orthoMatrix, m_Bitmap->GetTexture());
    if (!result)
    {
        return false;
    }

    // 다음 프레임의 3D 렌더링을 위해 Z 버퍼를 다시 켠다.
    m_Direct3D->TurnZBufferOn();

    m_Direct3D->EndScene();

    return true;
}
