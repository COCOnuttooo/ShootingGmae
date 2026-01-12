#include "Framework.h"
#include "RightCharacterImages.h"

RightCharacterImages::RightCharacterImages()
{
    translation = WIN_CENTER;
    SetAction(IDLE);
    AddAction();
    curAction = actions[state];
    curAction->Play();
    moveSpeed = 200.0f;

    // Calculate panel layout
    float panelPadding = UI_SECTION_WIDTH * 0.05f;
    float usableWidth = UI_SECTION_WIDTH - 2.0f * panelPadding;

    // Get actual texture sizes
    // Idle animation uses CharacterSitting.png
    Vector2 idleFrameSize = curAction->GetCurSize();

    // Stretch idle to fill the usable area
    float idleTargetWidth = usableWidth;
    float idleTargetHeight = WIN_HEIGHT * 0.65f;

    IdleScale.x = idleTargetWidth / idleFrameSize.x;
    IdleScale.y = idleTargetHeight / idleFrameSize.y;

    // Hit animation scale (sprite_sheet.png with 464x688 frames)
    float hitFrameWidth = 464.0f;
    float hitFrameHeight = 688.0f;

    // Stretch hit animation to fill the usable area
    float hitTargetWidth = usableWidth;
    float hitTargetHeight = WIN_HEIGHT * 0.65f;

    HitScale.x = hitTargetWidth / hitFrameWidth;
    HitScale.y = hitTargetHeight / hitFrameHeight;

    // Apply idle scale initially
    scale.x = IdleScale.x;
    scale.y = IdleScale.y;

    // Position in right panel center, slightly above center to leave room for gauge
    translation.x = WIN_WIDTH - UI_SECTION_WIDTH * 0.5f;
    translation.y = WIN_HEIGHT * 0.52f;
}

RightCharacterImages::~RightCharacterImages()
{
}

void RightCharacterImages::Update()
{
    if (KEY_DOWN('J'))
        SetHitAnimPlay();
    Character::Update();
}

void RightCharacterImages::AddAction()
{

    vector<Frame*> frames;
    Vector2 FrameSize = Vector2(720.f, 720.f);

    wstring str = L"CharacterSitting.png";
 
    frames.push_back(new Frame(str));   
    
    // 01 11 00 10
    // 03 13 04 14
    FrameSize = Vector2(464,688);
    actions.emplace(IDLE, new Animation(frames,0.1));
    frames.clear();
    
    str = L"sprite_sheet.png";
    
    for (UINT i = 0; i < 16; i++)
    {

        for (UINT j = 0; j < 15; j++)
            frames.push_back(new Frame(str,FrameSize.x* j,FrameSize.y* i,FrameSize.x,FrameSize.y));   
        
    }
    actions.emplace(HIT, new Animation(frames,0.06));
    frames.clear();
    actions[HIT]->SetAll(false);
    actions[HIT]->SetEndEvent([this]{this->ReturnToIdle();});
}

void RightCharacterImages::SetHitAnimPlay()
{
    SetAction(HIT);

    // Use pre-calculated hit scale for consistent sizing
    scale.x = HitScale.x;
    scale.y = HitScale.y;
}

void RightCharacterImages::ReturnToIdle()
{
    if (EndEvent!=nullptr)
    {
        EndEvent();
    }
    scale = IdleScale;
    SetAction(IDLE);
}
