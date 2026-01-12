#pragma once

class ShootingSkillAnimation : public Character
{
    enum State
    {
        IDLE
    };
public:
    ShootingSkillAnimation();
    ~ShootingSkillAnimation();
    void Update();
    void SetEndEvent(function<void()> EndEvent) { actions[IDLE]->SetEndEvent(EndEvent); }
    void AnimPlay();
    void StartShake(float duration = 0.5f, float intensity = 10.0f);
private:
    virtual void AddAction() override;

    bool isShaking = false;
    float shakeTimer = 0.0f;
    float shakeDuration = 0.5f;
    float shakeIntensity = 10.0f;
    Vector2 originalPosition;
};
