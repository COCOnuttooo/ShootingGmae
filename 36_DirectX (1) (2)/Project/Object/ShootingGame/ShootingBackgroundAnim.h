#pragma once

class ShootingBackgroundAnim : public Character
{
    enum State
    {
        MENU,
        GAME,
        GAMEOVER,
    };
public:
    ShootingBackgroundAnim();
    ShootingBackgroundAnim(wstring file);
    
    ~ShootingBackgroundAnim();
    void Update();
    void Render();

    void SetStateAnimation();
private:
    void AddAction() override;
    void AddAction(wstring file);
    
};
