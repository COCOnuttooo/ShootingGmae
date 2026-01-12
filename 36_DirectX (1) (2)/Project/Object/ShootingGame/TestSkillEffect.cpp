#include "Framework.h"
#include "TestSkillEffect.h"

TestSkillEffect::TestSkillEffect(wstring file)
    :Object(file)
{
    ShakeDirection = Vector2(1, 1);
    
}

TestSkillEffect::~TestSkillEffect()
{
}

void TestSkillEffect::Update()
{
    ShakeImage();
    Object::Update();
}

void TestSkillEffect::Render()
{
    Object::Render();
}

void TestSkillEffect::ShakeImage()
{
    translation += ShakeDirection * ShakeSpeed;
    if (translation.x < WIN_WIDTH * 0.5 + ShakeRate * WIN_WIDTH)
        ShakeDirection.x *= -1;
    if (translation.x > WIN_WIDTH * 0.5 - ShakeRate * WIN_WIDTH)
        ShakeDirection.x *= -1;
    if (translation.y < WIN_HEIGHT * 0.5 + ShakeRate * WIN_HEIGHT)
        ShakeDirection.y *= -1;
    if (translation.y > WIN_HEIGHT * 0.5 - ShakeRate * WIN_HEIGHT)
        ShakeDirection.y *= -1;
}
