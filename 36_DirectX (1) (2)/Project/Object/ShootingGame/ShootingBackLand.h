#pragma once

class ShootingBackLand : public Object
{
public:
    // isSecondBackground: 두 번째 배경 객체인지 여부 (초기 위치 설정에 사용)
    ShootingBackLand(wstring file);
    ~ShootingBackLand();

    void Update();
    void Render();
    // 배경의 무한 반복을 처리하는 핵심 함수
    void WrapPosition();
    void SetSecondBackround();
    float GetResetTime() {return ResetTimeFactor;}
private:
    float scrollSpeed; // 스크롤 속도 (픽셀/초)
    Vector2 InitialScaleFactor;
    float TimerFactor = 75.f;
    float ResetTimeFactor = 6.f;
    float Timer = 0.0f;
    ID3D11RasterizerState* rsState_ScissorEnabled;
    ID3D11RasterizerState* rsState_Default;

    ID3D11DeviceContext* dc;
};
