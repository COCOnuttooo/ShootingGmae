#include "Framework.h"
#include "ShootingBackLand.h"

ShootingBackLand::ShootingBackLand(wstring file)
    :Object(file)
{
    translation.x = GAME_CENTER_X;
    scale.x = GAME_AREA_WIDTH / texture->GetSize().x;
    scale.y = WIN_HEIGHT/texture->GetSize().y;
    InitialScaleFactor = scale;
    TextureSize.x = WIN_WIDTH;
    TextureSize.y = WIN_HEIGHT;
    translation.y = WIN_HEIGHT * 0.15f;
    scrollSpeed = 100.0f; // 예시: 초당 100픽셀 위로 이동
    Device* deviceInstance = Device::GetInstance();
    
    rsState_ScissorEnabled = deviceInstance->GetScissorEnabledRSState();
    rsState_Default = deviceInstance->GetDefaultRSState();
}

ShootingBackLand::~ShootingBackLand()
{
}

void ShootingBackLand::Update()
{
    // 1. 배경을 위로 이동
    // 스크롤 방향이 위쪽이므로 translation.y에 Time::Delta() * scrollSpeed를 더합니다.
    //translation.y -= Time::Delta() * scrollSpeed; 

    // 2. 화면 밖으로 나갔는지 확인하고 랩핑 처리 (예시 화면 높이 1000.0f)
    // 실제 게임의 화면 높이를 전달해야 합니다.

    // 3. Transform::Update()를 호출하여 world 행렬을 갱신합니다.
    scale.x += Time::Delta() * 0.2f;
    scale.y += Time::Delta() * 0.2f;
    Timer+= Time::Delta();
    translation.y -= Time::Delta() * TimerFactor;
    WrapPosition();
    Object::Update();
}

void ShootingBackLand::Render()
{
    //Object::Render();
    //DC->RSSetState(rsState_ScissorEnabled);
    vertexBuffer->SetBuffer();
    indexBuffer->SetBuffer();

    vertexShader->SetShader();
    pixelShader->SetShader();

    worldBuffer->SetData(world);
    worldBuffer->VSSetBuffer(0);

    if (texture!= nullptr)
    {
        texture->SetPS();
    }
    DC->RSSetState(rsState_ScissorEnabled); 
    
    // Scissor 영역 정의 (1:2:1 게임 영역)
    D3D11_RECT scissorRect = {};
    scissorRect.top = 0;
    scissorRect.left = static_cast<LONG>(GAME_LEFT);
    scissorRect.bottom = static_cast<LONG>(WIN_HEIGHT);
    scissorRect.right = static_cast<LONG>(GAME_RIGHT);  
    
    // 1-3. Device Context에 적용
    DC->RSSetScissorRects(1, &scissorRect);

    
    DC->DrawIndexed(indices.size(), 0, 0);
    DC->RSSetState(rsState_Default); 


}

void ShootingBackLand::WrapPosition()
{
    if (Timer > ResetTimeFactor)
    {
        Timer = 0.0f;
        scale = InitialScaleFactor;
    }
    if (translation.y <= WIN_HEIGHT * 0.15f - TimerFactor*ResetTimeFactor)
    {
        translation.y = WIN_HEIGHT * 0.15f;
        scale = InitialScaleFactor;
    }
}

void ShootingBackLand::SetSecondBackround()
{
}
