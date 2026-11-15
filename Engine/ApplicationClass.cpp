#include "ApplicationClass.h"


ApplicationClass::ApplicationClass()
{
    m_Direct3D = 0;
    m_Camera = 0;
    m_TextureShader = 0;
    m_Sprite = 0;
    m_Timer = 0;
}


ApplicationClass::ApplicationClass(const ApplicationClass& other)
{
}


ApplicationClass::~ApplicationClass()
{
}


bool ApplicationClass::Initialize(int screenWidth, int screenHeight, HWND hwnd)
{
    char spriteFilename[128];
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

    // 이미지 경로 대신 스프라이트 정의 파일을 넘긴다. 이 파일에는 어떤 이미지를 몇 ms 간격으로 바꿔 보여 줄지 적혀 있다.
    strcpy_s(spriteFilename, "../data/sprite_data_01.txt");

    m_Sprite = new SpriteClass;

    result = m_Sprite->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), screenWidth, screenHeight,
                                  spriteFilename, 50, 50);
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the sprite object.", L"Error", MB_OK);
        return false;
    }

    m_Timer = new TimerClass;

    result = m_Timer->Initialize();
    if (!result)
    {
        MessageBox(hwnd, L"Could not initialize the timer object.", L"Error", MB_OK);
        return false;
    }

    return true;
}


void ApplicationClass::Shutdown()
{
    if (m_Timer)
    {
        delete m_Timer;
        m_Timer = 0;
    }

    if (m_Sprite)
    {
        m_Sprite->Shutdown();
        delete m_Sprite;
        m_Sprite = 0;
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
    float frameTime;
    bool result;

    // 지난 프레임부터 지금까지 걸린 시간을 재서 그만큼 스프라이트 애니메이션을 진행시킨다. 먼저 갱신하고 그다음에 그린다.
    m_Timer->Frame();
    frameTime = m_Timer->GetTime();

    m_Sprite->Update(frameTime);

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

    result = m_Sprite->Render(m_Direct3D->GetDeviceContext());
    if (!result)
    {
        return false;
    }

    // 투영 행렬 자리에 직교 행렬을 넘긴다. GetTexture()는 이번 프레임에 보여 줄 텍스처 한 장을 돌려준다.
    result = m_TextureShader->Render(m_Direct3D->GetDeviceContext(), m_Sprite->GetIndexCount(), worldMatrix, viewMatrix,
                                     orthoMatrix, m_Sprite->GetTexture());
    if (!result)
    {
        return false;
    }

    // 다음 프레임의 3D 렌더링을 위해 Z 버퍼를 다시 켠다.
    m_Direct3D->TurnZBufferOn();

    m_Direct3D->EndScene();

    return true;
}
