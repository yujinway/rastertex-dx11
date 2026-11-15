#ifndef _APPLICATIONCLASS_H_
#define _APPLICATIONCLASS_H_

#include "CameraClass.h"
#include "d3dclass.h"
#include "FontShaderClass.h"
#include "FontClass.h"
#include "TextClass.h"

const bool FULL_SCREEN = false;
const bool VSYNC_ENABLED = true;
const float SCREEN_DEPTH = 1000.0f;
const float SCREEN_NEAR = 0.3f;

class ApplicationClass
{
public:
    ApplicationClass();
    ApplicationClass(const ApplicationClass&);
    ~ApplicationClass();

    bool Initialize(int, int, HWND);
    void Shutdown();
    bool Frame();

    bool Render();

private:
    D3DClass* m_Direct3D;
    CameraClass* m_Camera;
    FontShaderClass* m_FontShader;
    FontClass* m_Font;
    TextClass *m_TextString1, *m_TextString2;
};

#endif
