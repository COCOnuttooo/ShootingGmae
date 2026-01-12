#include "Framework.h"
#include "ShootingSkillAnimation.h"

ShootingSkillAnimation::ShootingSkillAnimation()
{
    translation = WIN_CENTER;
    SetAction(IDLE);
    AddAction();
    scale.x = 2;
    scale.y = 2;
    curAction = actions[state];
    curAction->SetAll(false);
    curAction->Play();
}

ShootingSkillAnimation::~ShootingSkillAnimation()
{
}

void ShootingSkillAnimation::Update()
{
    if (isShaking)
    {
        shakeTimer += Time::Delta();

        if (shakeTimer >= shakeDuration)
        {
            isShaking = false;
            translation = originalPosition;
        }
        else
        {
            float progress = shakeTimer / shakeDuration;
            float currentIntensity = shakeIntensity * (1.0f - progress);

            float offsetX = ((rand() % 200 - 100) / 100.0f) * currentIntensity;
            float offsetY = ((rand() % 200 - 100) / 100.0f) * currentIntensity;

            translation = originalPosition + Vector2(offsetX, offsetY);
        }
    }

    Character::Update();
}

void ShootingSkillAnimation::StartShake(float duration, float intensity)
{
    isShaking = true;
    shakeTimer = 0.0f;
    shakeDuration = duration;
    shakeIntensity = intensity;
    originalPosition = translation;
}

void ShootingSkillAnimation::AnimPlay()
{
    curAction->Play();
    StartShake();
}

void ShootingSkillAnimation::AddAction()
{
    vector<Frame*> frames;
    Vector2 FrameSize = Vector2(560.f, 560.f);
    //vector2 FrameSize = vector2(size.x, size.y);
    //////////////////////////////////////////////////////////////////////////

    wstring str = L"SkillAnim.png";
    for (UINT i = 0; i < 12; i++)
    {
        for (UINT j = 0; j < 5; j++)
        {
            
            frames.push_back(new Frame(str,FrameSize.x* j,FrameSize.y* i,FrameSize.x,FrameSize.y));   
        }
    }

    actions.emplace(IDLE, new Animation(frames,0.05));
    frames.clear();

    ////////////////////////////////////////////////////////////////////////////

}
