#pragma once

// timeGetTime의 구현이 들어 있는 winmm.lib를 링크한다.
#pragma comment(lib, "winmm.lib")

#include <windows.h>
#include <mmsystem.h>

// 초당 프레임 수(FPS)를 1초 간격으로 측정한다.
class FpsClass
{
public:
    FpsClass();
    FpsClass(const FpsClass&);
    ~FpsClass();

    void Initialize();
    void Frame();
    int GetFps();

private:
    int m_fps;                 // 마지막으로 끝난 1초 구간의 프레임 수 (GetFps의 반환값)
    int m_count;               // 현재 1초 구간에서 지금까지 렌더링한 프레임 수
    unsigned long m_startTime; // 현재 1초 구간의 시작 시각 (timeGetTime 값, 밀리초)
};
