#pragma once

class RightCharacterImages : public Character
{
    enum State
    {
        IDLE,
        HIT
    };
public:
    RightCharacterImages();
    ~RightCharacterImages();

    void Update();
    virtual void AddAction() override;
    void SetHitAnimPlay();
    void ReturnToIdle();

    Vector2 IdleScale;
    Vector2 HitScale;
    void SetEndEvent(function<void()> EndEvent) { this->EndEvent = EndEvent; }

private:
    function<void()> EndEvent = nullptr;

    
};
