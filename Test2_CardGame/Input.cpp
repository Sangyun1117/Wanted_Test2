#include "Input.h"

bool Input::GetKey(int keyCode)
{
    return keyStates[keyCode].isKeyDown;
}

bool Input::GetKeyDown(int keyCode)
{
    return !keyStates[keyCode].previouseKeyDown
        && keyStates[keyCode].isKeyDown;
}

bool Input::GetKeyUp(int keyCode)
{
    return keyStates[keyCode].previouseKeyDown
        && !keyStates[keyCode].isKeyDown;
}

void Input::ProcessInput()
{
    // 키보드 입력 처리
    for (int ix = 0; ix < 255; ++ix)
    {
        keyStates[ix].isKeyDown
            = GetAsyncKeyState(ix) & 0x8000;
    }
}

void Input::SavePreviouseKeyStates()
{
    for (int ix = 0; ix < 255; ++ix)
    {
        keyStates[ix].previouseKeyDown
            = keyStates[ix].isKeyDown;
    }
}
