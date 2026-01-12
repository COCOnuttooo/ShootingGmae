#pragma once

class TestSkillEffect : public Object
{
public:
    TestSkillEffect(wstring file);
    ~TestSkillEffect();
    
    void Update();
    void Render();
    void ShakeImage();
private:
    float ShakeRate = 0.1f;
    float ShakeSpeed = 10.0f;
    Vector2 ShakeDirection;
    
};
