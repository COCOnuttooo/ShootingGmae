#include "Framework.h"
#include "ShootingBackground.h"
// ShootingBackground 생성자 수정
ShootingBackground::ShootingBackground(wstring file)
    :Object(file)
{
    // 1. 초기 위치 설정 (게임 영역 중앙)
    translation.x = GAME_CENTER_X;

    scale.x = GAME_AREA_WIDTH / texture->GetSize().x;
    //scale.y = WIN_HEIGHT/texture->GetSize().y + 0.001;
    //
    
    InitialScaleFactor = scale;
    TextureSize.x = GAME_AREA_WIDTH;
    TextureSize.y = 9000.f;
    // 첫 번째 배경은 화면 중앙, 두 번째 배경은 첫 번째 배경 바로 위 (y축은 하단이 0이라고 가정)
    //if (!isSecondBackground)
    //    translation.y = screenSize.y * 0.5f;
    //else
    //    translation.y = screenSize.y * 1.5f; // 첫 번째 배경(Y=0.5*H) 바로 위에 배치 (Y=1.5*H)

    // 2. 스크롤 속도 설정 (원하는 속도로 변경하세요)
    scrollSpeed = 100.0f; // 예시: 초당 100픽셀 위로 이동

    // 3. 셰이더 및 텍스처 로드 및 Mesh 생성 유지
    // ...
}

ShootingBackground::~ShootingBackground()
{
}

// 배경화면 업데이트
void ShootingBackground::Update()
{
    // 1. 배경을 위로 이동
    // 스크롤 방향이 위쪽이므로 translation.y에 Time::Delta() * scrollSpeed를 더합니다.
    translation.y -= Time::Delta() * scrollSpeed * 8.f; 

    // 2. 화면 밖으로 나갔는지 확인하고 랩핑 처리 (예시 화면 높이 1000.0f)
    // 실제 게임의 화면 높이를 전달해야 합니다.
    WrapPosition(WIN_HEIGHT); 

    // 3. Transform::Update()를 호출하여 world 행렬을 갱신합니다.
    // scale.x += Time::Delta() * 0.2;
    // scale.y += Time::Delta() * 0.2;
    Transform::Update(); 
}

// 배경의 무한 반복을 처리하는 핵심 함수
void ShootingBackground::WrapPosition(float screenHeight)
{
    if (translation.y <= -TextureSize.y * 0.5f)
    {
        translation.y = WIN_HEIGHT + TextureSize.y * 0.5f;
        //scale= InitialScaleFactor;
    }
}

void ShootingBackground::SetSecondBackround()
{
    translation.y = TextureSize.y;
}
