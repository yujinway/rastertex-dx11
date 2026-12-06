#include "FpsClass.h"

FpsClass::FpsClass()
{
}

FpsClass::FpsClass(const FpsClass&)
{
}

FpsClass::~FpsClass()
{
}

void FpsClass::Initialize()
{
    m_fps = 0;
    m_count = 0;

    // 첫 1초 구간의 시작 시각을 기록한다. timeGetTime은 시스템 시작 후 경과 시간을 밀리초로 반환한다.
    m_startTime = timeGetTime();

    return;
}

void FpsClass::Frame()
{
    m_count++;

    // 구간 시작 후 1000ms가 지나면 누적된 프레임 수를 m_fps에 저장한다.
    // 그 뒤 m_count를 0으로 초기화하고, 현재 시각을 다음 구간의 시작 시각으로 기록한다.
    if (timeGetTime() >= (m_startTime + 1000))
    {
        m_fps = m_count;
        m_count = 0;

        m_startTime = timeGetTime();
    }

    return;
}

int FpsClass::GetFps()
{
    return m_fps;
}
