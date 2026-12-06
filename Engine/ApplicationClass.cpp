#include "ApplicationClass.h"


ApplicationClass::ApplicationClass()
{
    m_Direct3D = 0;
    m_Camera = 0;
    m_FontShader = 0;
    m_Font = 0;
    m_Fps = 0;
    m_FpsString = 0;
}


ApplicationClass::ApplicationClass(const ApplicationClass& other)
{
}


ApplicationClass::~ApplicationClass()
{
}


bool ApplicationClass::Initialize(int screenWidth, int screenHeight, HWND hwnd)
{
    char fpsString[32];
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

    // 카메라 위치가 고정이므로 뷰 행렬을 초기화 때 한 번만 계산한다.
    m_Camera->SetPosition(0.0f, 0.0f, -10.0f);
    m_Camera->Render();

    m_FontShader = new FontShaderClass;

    result = m_FontShader->Initialize(m_Direct3D->GetDevice(), hwnd);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the font shader object.", L"Error", MB_OK);
        return false;
    }

    // 폰트 텍스처와 글자별 UV 정보는 모든 TextClass가 공유하므로 FontClass는 하나만 생성한다.
    m_Font = new FontClass;

    result = m_Font->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), 0);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the font object.", L"Error", MB_OK);
        return false;
    }

    m_Fps = new FpsClass;

    m_Fps->Initialize();

    // FPS가 가질 수 없는 값(-1)으로 초기화해서 첫 UpdateFps 호출 때 텍스트가 반드시 갱신되게 한다.
    m_previousFps = -1;

    // 첫 FPS 측정은 1초 뒤에 끝나므로 초기 텍스트를 "Fps: 0"으로 설정한다.
    strcpy_s(fpsString, "Fps: 0");

    m_FpsString = new TextClass;

    result = m_FpsString->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), screenWidth,
                                     screenHeight, 32, m_Font, fpsString, 10, 10, 0.0f, 1.0f, 0.0f);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the fps text object.", L"Error", MB_OK);
        return false;
    }

    return true;
}


void ApplicationClass::Shutdown()
{
    if (m_FpsString)
    {
        m_FpsString->Shutdown();
        delete m_FpsString;
        m_FpsString = 0;
    }

    // FpsClass는 D3D 자원을 갖지 않으므로 Shutdown 없이 delete만 호출한다.
    if (m_Fps)
    {
        delete m_Fps;
        m_Fps = 0;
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

    result = UpdateFps();
    if (!result)
    {
        return false;
    }

    result = Render();
    if (!result)
    {
        return false;
    }

    return true;
}


bool ApplicationClass::UpdateFps()
{
    char tempString[16], finalString[16];
    float red, green, blue;
    int fps;
    bool result;

    m_Fps->Frame();

    fps = m_Fps->GetFps();

    // FPS 값은 최대 1초에 한 번 바뀐다. 이전 값과 같으면 정점 버퍼를 다시 쓰지 않고 반환한다.
    if (m_previousFps == fps)
    {
        return true;
    }

    m_previousFps = fps;

    // 표시 자릿수를 최대 다섯 자리로 제한한다.
    if (fps > 99999)
    {
        fps = 99999;
    }

    sprintf_s(tempString, "%d", fps);

    strcpy_s(finalString, "Fps: ");
    strcat_s(finalString, tempString);

    if (fps >= 60)
    {
        red = 0.0f;
        green = 1.0f;
        blue = 0.0f;
    }
    else if (fps >= 30)
    {
        red = 1.0f;
        green = 1.0f;
        blue = 0.0f;
    }
    else
    {
        red = 1.0f;
        green = 0.0f;
        blue = 0.0f;
    }

    result = m_FpsString->UpdateText(m_Direct3D->GetDeviceContext(), m_Font, finalString, 10, 10, red, green, blue);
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

    // 나중에 그린 텍스트가 앞에 보이도록 Z 버퍼를 끈다.
    // 폰트 픽셀 셰이더가 검은 배경 픽셀의 알파를 0으로 만들므로, 알파 블렌딩을 켜서 그 부분을 투명하게 처리한다.
    m_Direct3D->TurnZBufferOff();
    m_Direct3D->EnableAlphaBlending();

    m_FpsString->Render(m_Direct3D->GetDeviceContext());

    result = m_FontShader->Render(m_Direct3D->GetDeviceContext(), m_FpsString->GetIndexCount(), worldMatrix,
                                  viewMatrix, orthoMatrix, m_Font->GetTexture(), m_FpsString->GetPixelColor());
    if (!result)
    {
        return false;
    }

    // 3D 렌더링 기본 상태(Z 버퍼 켬, 알파 블렌딩 끔)로 복구한다.
    m_Direct3D->TurnZBufferOn();
    m_Direct3D->DisableAlphaBlending();

    m_Direct3D->EndScene();

    return true;
}
