#include "Framework.h"
#include "ShootingBackgroundAnim.h"

ShootingBackgroundAnim::ShootingBackgroundAnim()
{
    translation = WIN_CENTER;
    AddAction();
    SetAction(MENU);
    curAction = actions[state];
    curAction->Play();
    translation = { WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.5f };
    scale = {WIN_HEIGHT/540.f, WIN_HEIGHT/540.f};
}

ShootingBackgroundAnim::ShootingBackgroundAnim(wstring file)
{
    
}

ShootingBackgroundAnim::~ShootingBackgroundAnim()
{
}

void ShootingBackgroundAnim::Update()
{
    Character::Update();
}

void ShootingBackgroundAnim::Render()
{
    Character::Render();
}

void ShootingBackgroundAnim::SetStateAnimation()
{
}

void ShootingBackgroundAnim::AddAction()
{
    vector<Frame*> frames;
    Vector2 FrameSize = Vector2(540.f, 540.f);
    wstring str = L"BackgroundSpriteMenu2.png";
    for (int i = 0; i < 12; i++)
    {
    
        for (int j = 0; j < 12; j++)
        {
            
            frames.push_back(new Frame(str,FrameSize.x* j,FrameSize.y* i,FrameSize.x,FrameSize.y));   
        }
        
    }
    actions.emplace(MENU, new Animation(frames,0.13));
    frames.clear();
   
}

void ShootingBackgroundAnim::AddAction(wstring file)
{
}
