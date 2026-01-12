#pragma once
#include "Framework.h"

// ... (Shader, Texture, Vertex 구조체 전방 선언 유지) ...

class ShootingBackground : public Object
{
public:
    // isSecondBackground: 두 번째 배경 객체인지 여부 (초기 위치 설정에 사용)
    ShootingBackground(wstring file);
    ~ShootingBackground();

    void Update();

    // 배경의 무한 반복을 처리하는 핵심 함수
    void WrapPosition(float screenHeight);
    void SetSecondBackround();
private:

private:
    // ... (렌더링 관련 멤버 변수 유지: shader, texture, vertexBuffer 등) ...

    XMFLOAT2 size; 
    float scrollSpeed; // 스크롤 속도 (픽셀/초)
    Vector2 InitialScaleFactor;
};