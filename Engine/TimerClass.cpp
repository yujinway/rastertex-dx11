#include "TimerClass.h"

TimerClass::TimerClass()
{
}

TimerClass::TimerClass(const TimerClass&)
{
}

TimerClass::~TimerClass()
{
}

bool TimerClass::Initialize()
{
    INT64 frequency;

    // 고해상도 카운터가 1초에 몇 번 증가하는지 물어본다. 0이면 이 기능을 지원하지 않는 시스템이다.
    QueryPerformanceFrequency((LARGE_INTEGER*)&frequency);
    if (frequency == 0)
    {
        return false;
    }

    m_frequency = (float)frequency;

    // 첫 프레임의 경과 시간을 잴 기준점을 찍어 둔다.
    QueryPerformanceCounter((LARGE_INTEGER*)&m_startTime);

    return true;
}

void TimerClass::Frame()
{
    INT64 currentTime;
    INT64 elapsedTicks;

    QueryPerformanceCounter((LARGE_INTEGER*)&currentTime);

    elapsedTicks = currentTime - m_startTime;

    // 지나간 틱 수 / 초당 틱 수 = 지나간 시간(초). 60fps면 약 0.0167이 나온다.
    m_frameTime = (float)elapsedTicks / m_frequency;

    // 지금 시각이 다음 프레임의 기준점이 된다.
    m_startTime = currentTime;

    return;
}

float TimerClass::GetTime()
{
    return m_frameTime;
}
