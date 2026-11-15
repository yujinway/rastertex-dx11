#pragma once

#include <windows.h>

// 지난 프레임부터 지금까지 걸린 시간을 매 프레임 잰다. 언리얼 Tick이 받는 DeltaTime을 직접 만드는 클래스다.
class TimerClass
{
public:
    TimerClass();
    TimerClass(const TimerClass&);
    ~TimerClass();

    bool Initialize();
    void Frame();

    float GetTime();

private:
    float m_frequency; // 카운터가 1초에 증가하는 횟수(틱/초)
    INT64 m_startTime; // 지난번에 잰 카운터 값
    float m_frameTime; // 지난 프레임이 걸린 시간(초)
};
